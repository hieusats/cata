#include "cata/host.hpp"

#include <algorithm>
#include <array>
#include <cerrno>
#include <charconv>
#include <chrono>
#include <ctime>
#include <iostream>
#include <netinet/in.h>
#include <optional>
#include <poll.h>
#include <string>
#include <string_view>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>
#include <utility>
#include <variant>

namespace cata::http {
std::pair<unsigned, std::string> discover(std::string_view path, const worker::Ready& ready, std::time_t created);
}

namespace {
using namespace std::chrono;
using namespace cata::worker;
using Text = std::string_view;
using Clock = steady_clock;
constexpr std::size_t header_limit = 16 * 1024;
constexpr std::size_t body_limit = 256 * 1024 * 1024;

struct Socket {
    explicit Socket(int fd) : fd(fd) {}
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
    ~Socket() { if (fd >= 0) ::close(fd); }
    int fd;
};

bool wait_for(int fd, short events, Clock::time_point until) {
    pollfd item{fd, events, 0};
    for (;;) {
        const auto left = ceil<milliseconds>(until - Clock::now()).count();
        if (left <= 0) return false;
        const int n = poll(&item, 1, static_cast<int>(left));
        if (n < 0 && errno == EINTR) continue;
        return n > 0 && Clock::now() < until;
    }
}

bool send_all(int fd, Text bytes, Clock::time_point until) {
    while (!bytes.empty()) {
        if (!wait_for(fd, POLLOUT, until)) return false;
        const auto n = send(fd, bytes.data(), bytes.size(), MSG_NOSIGNAL);
        if (n < 0 && (errno == EINTR || errno == EAGAIN)) continue;
        if (n <= 0) return false;
        bytes.remove_prefix(static_cast<std::size_t>(n));
    }
    return true;
}

ssize_t receive(int fd, char* out, std::size_t size, Clock::time_point until) {
    while (wait_for(fd, POLLIN, until)) {
        const auto n = recv(fd, out, size, 0);
        if (n >= 0 || (errno != EINTR && errno != EAGAIN)) return n;
    }
    return -1;
}

bool token(Text value) {
    return !value.empty() && value.find_first_not_of(
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!#$%&'*+-.^_`|~") == Text::npos;
}

struct Request {
    Text method, path;
    std::size_t length;
};
using Frame = std::variant<Request, unsigned>;

Frame parse(Text head, Text authority) {
    const auto end = head.find("\r\n");
    const Text line = head.substr(0, end);
    const auto first = line.find(' '), last = line.rfind(' ');
    if (first == last || !token(line.substr(0, first))) return 400u;
    const Text target = line.substr(first + 1, last - first - 1);
    const Text version = line.substr(last + 1);
    if (!target.starts_with('/') || target.contains('#') ||
        std::ranges::any_of(target, [](unsigned char c) { return c <= 32 || c >= 127; }) ||
        (version != "HTTP/1.1" && version != "HTTP/1.0")) return 400u;
    head.remove_prefix(end + 2);
    std::optional<std::size_t> length;
    bool host = false;
    while (!head.empty()) {
        const auto next = head.find("\r\n");
        const auto field = head.substr(0, next);
        head.remove_prefix(next + 2);
        const auto colon = field.find(':');
        if (colon == Text::npos || !token(field.substr(0, colon))) return 400u;
        std::string name(field.substr(0, colon));
        for (char& c : name) if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        Text value = field.substr(colon + 1);
        if (std::ranges::any_of(value, [](unsigned char c) { return (c < 32 && c != '\t') || c == 127; })) return 400u;
        while (value.starts_with(' ') || value.starts_with('\t')) value.remove_prefix(1);
        while (value.ends_with(' ') || value.ends_with('\t')) value.remove_suffix(1);
        if (name == "host") {
            if (host) return 400u;
            if (value != authority && value != "127.0.0.1") return 403u;
            host = true;
        } else if (name == "origin") {
            if (!value.starts_with("http://") || value.substr(7) != authority) return 403u;
        } else if (name == "transfer-encoding") {
            return 400u;
        } else if (name == "expect") {
            return 417u;
        } else if (name == "content-length") {
            if (length || value.empty() || value.find_first_not_of("0123456789") != Text::npos) return 400u;
            std::size_t count;
            const auto result = std::from_chars(value.data(), value.data() + value.size(), count);
            if (result.ec != std::errc{} || count > body_limit) return 413u;
            length = count;
        }
    }
    if (!host && version == "HTTP/1.1") return 400u;
    return Request{line.substr(0, first), target.substr(0, target.find('?')), length.value_or(0)};
}

Frame read_request(int fd, Text authority, std::array<char, header_limit>& buffer) {
    const auto until = Clock::now() + 1s;
    std::size_t used = 0;
    while (used < buffer.size()) {
        const auto n = receive(fd, buffer.data() + used, buffer.size() - used, until);
        if (n <= 0) return Clock::now() >= until ? 408u : 400u;
        const auto scan = used < 3 ? 0 : used - 3;
        used += static_cast<std::size_t>(n);
        const Text bytes(buffer.data(), used);
        const auto end = bytes.find("\r\n\r\n", scan);
        if (end == Text::npos) continue;
        auto frame = parse(bytes.substr(0, end + 2), authority);
        auto* request = std::get_if<Request>(&frame);
        if (!request) return frame;
        std::size_t received = used - end - 4;
        std::array<char, 8192> discard;
        while (received < request->length) {
            const auto count = receive(fd, discard.data(), std::min(discard.size(), request->length - received), until);
            if (count <= 0) return Clock::now() >= until ? 408u : 400u;
            received += static_cast<std::size_t>(count);
        }
        if (Clock::now() >= until) return 408u;
        return frame;
    }
    return 431u;
}

Text status(unsigned code) {
    switch (code) {
        case 200: return "200 OK";
        case 400: return "400 Bad Request";
        case 403: return "403 Forbidden";
        case 404: return "404 Not Found";
        case 405: return "405 Method Not Allowed";
        case 408: return "408 Request Timeout";
        case 413: return "413 Content Too Large";
        case 417: return "417 Expectation Failed";
        case 431: return "431 Request Header Fields Too Large";
        default: return "503 Service Unavailable";
    }
}

void respond(int fd, unsigned code, Text body = R"({"error":"request_rejected"})") {
    std::string head = "HTTP/1.0 " + std::string(status(code)) + "\r\nConnection: close\r\n";
    if (code == 405) head += "Allow: GET\r\n";
    head += "Content-Type: application/json\r\nContent-Length: " + std::to_string(body.size()) + "\r\n\r\n";
    const auto until = Clock::now() + 250ms;
    if (send_all(fd, head, until)) send_all(fd, body, until);
}

struct Service {
    Host host;
    std::optional<Started> started;
    std::time_t created{};
    unsigned dispatched = 0;

    bool ready() {
        if (!started) {
            auto result = host.start(Dialect::inkling, {"/proc/self/exe", "--child"}, 2s);
            auto* child = std::get_if<Started>(&result);
            if (!child) return false;
            started = *child;
            created = std::time(nullptr);
        }
        siginfo_t exited{};
        return host.state() == HostState::ready &&
               waitid(P_ALL, 0, &exited, WEXITED | WNOHANG | WNOWAIT) == 0 && !exited.si_pid;
    }

    bool serve(int listener, Text authority) {
        if (!wait_for(listener, POLLIN, Clock::now() + 60s)) return false;
        Socket peer(accept4(listener, nullptr, nullptr, SOCK_NONBLOCK | SOCK_CLOEXEC));
        if (peer.fd < 0) return false;
        std::array<char, header_limit> buffer;
        const auto frame = read_request(peer.fd, authority, buffer);
        if (const auto* error = std::get_if<unsigned>(&frame)) {
            respond(peer.fd, *error);
        } else {
            ++dispatched;
            const auto& request = std::get<Request>(frame);
            if (request.method != "GET") respond(peer.fd, 405);
            else if (!ready()) respond(peer.fd, 503);
            else {
                const auto [code, body] = cata::http::discover(request.path, started->capabilities, created);
                respond(peer.fd, code, body);
            }
        }
        shutdown(peer.fd, SHUT_WR);
        return true;
    }
};

bool query(Service& service, int listener, const sockaddr_in& address, Text authority, Text path, bool demo) {
    Socket client(socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0));
    const auto until = Clock::now() + 2s;
    if (connect(client.fd, reinterpret_cast<const sockaddr*>(&address), sizeof(address)) != 0 &&
        (errno != EINPROGRESS || !wait_for(client.fd, POLLOUT, until))) return false;
    const std::string request = "GET " + std::string(path) + " HTTP/1.1\r\nHost: " + std::string(authority) + "\r\n\r\n";
    if (!send_all(client.fd, request, until) || !service.serve(listener, authority)) return false;
    std::array<char, 4096> buffer;
    std::size_t used = 0;
    for (;;) {
        if (used == buffer.size()) return false;
        const auto n = receive(client.fd, buffer.data() + used, buffer.size() - used, until);
        if (n < 0) return false;
        if (!n) break;
        used += static_cast<std::size_t>(n);
    }
    const Text wire(buffer.data(), used);
    const auto split = wire.find("\r\n\r\n");
    if (split == Text::npos) return false;
    const Text body = wire.substr(split + 4);
    if (wire.substr(0, split) != "HTTP/1.0 200 OK\r\nConnection: close\r\nContent-Type: application/json\r\nContent-Length: " +
                                 std::to_string(body.size())) return false;
    if (path == "/health") {
        if (body != R"({"status":"ok","ready":true,"loaded":true,"service":"strata","model":"cata-synthetic","family":"inkling","images":false,"image_generation":false,"api_key":false,"max_context":64})") return false;
    } else if (!body.starts_with(R"({"object":"list","data":[{"id":"cata-synthetic",)")) return false;
    if (demo) std::cout << "GET " << path << '\n' << wire << '\n' << std::flush;
    return true;
}
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    const Text mode = argv[1];
    if (mode == "--child" && argc == 2) {
        std::cout << "READY 64 stop\n" << std::flush;
        char command[5];
        return std::cin.read(command, 5) && Text(command, 5) == "QUIT\n" ? 0 : 1;
    }
    const bool measure = mode == "--measure", demo = mode == "--demo";
    unsigned count = 0;
    if (mode == "--serve" || mode == "--cold") {
        if (argc != 3) return 2;
        const Text arg = argv[2];
        const auto end = arg.data() + arg.size();
        const auto result = std::from_chars(arg.data(), end, count);
        if (result.ec != std::errc{} || result.ptr != end || !count || count > 64) return 2;
    } else if (argc != 2 || (!demo && !measure)) return 2;

    Socket listener(socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0));
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    socklen_t size = sizeof(address);
    if (bind(listener.fd, reinterpret_cast<sockaddr*>(&address), size) != 0 ||
        getsockname(listener.fd, reinterpret_cast<sockaddr*>(&address), &size) != 0 ||
        address.sin_addr.s_addr != htonl(INADDR_LOOPBACK) || listen(listener.fd, 16) != 0) return 1;
    const auto authority = "127.0.0.1:" + std::to_string(ntohs(address.sin_port));
    Service service;
    if (mode != "--cold" && !service.ready()) return 1;
    if (measure) {
        std::cout << "ready\n" << std::flush;
        char go[3];
        if (!std::cin.read(go, 3) || Text(go, 3) != "go\n") return 1;
    } else {
        std::cout << (mode == "--cold" ? "listening: " : "ready: ") << "http://" << authority << '\n' << std::flush;
    }
    if (demo || measure) {
        if (!query(service, listener.fd, address, authority, "/health", demo)) return 1;
        if (demo && !query(service, listener.fd, address, authority, "/v1/models", true)) return 1;
        if (measure) std::cout << "done 1 0 health.200.ready.64\n" << std::flush;
    } else {
        for (unsigned i = 0; i < count; ++i) if (!service.serve(listener.fd, authority)) return 1;
    }
    if (service.started && service.host.close(service.started->epoch, 2s)) return 1;
    if (!measure) std::cout << "closed dispatched=" << service.dispatched << " workers=" << service.host.epoch().value << '\n';
    return std::cout.flush() ? 0 : 1;
}
