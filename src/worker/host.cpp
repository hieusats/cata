#include "cata/host.hpp"

#include <cerrno>
#include <csignal>
#include <poll.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

#ifndef CATA_HOST_PROBE

#include <spawn.h>
#include <sys/syscall.h>

namespace cata::worker {
namespace {
using namespace std::chrono;
using Text = std::string_view;

bool valid(milliseconds timeout) {
    return timeout > 0ms && timeout <= 24h;
}

std::optional<Failure> wait_for(int fd, short events, steady_clock::time_point deadline) {
    pollfd item{fd, events, 0};
    for (;;) {
        const auto left = ceil<milliseconds>(deadline - steady_clock::now()).count();
        if (left <= 0) return Failure{"timeout"};
        const int n = poll(&item, 1, static_cast<int>(left));
        if (n < 0 && errno == EINTR) continue;
        if (n < 0) return Failure{"poll"};
        if (!n || steady_clock::now() >= deadline) return Failure{"timeout"};
        return std::nullopt;
    }
}

pid_t launch(int socket, char** args) {
    posix_spawn_file_actions_t actions;
    if (posix_spawn_file_actions_init(&actions)) return -1;
    pid_t pid;
    const bool failed = posix_spawn_file_actions_adddup2(&actions, socket, STDIN_FILENO) ||
                        posix_spawn_file_actions_adddup2(&actions, socket, STDOUT_FILENO) ||
                        posix_spawn_file_actions_addclosefrom_np(&actions, 3) ||
                        posix_spawn(&pid, args[0], &actions, nullptr, args, environ);
    posix_spawn_file_actions_destroy(&actions);
    return failed ? -1 : pid;
}
}

Host::~Host() { reap(true); }

void Host::reap(bool terminate) {
    if (pid_ > 0) {
        int status;
        pid_t result;
        do result = waitpid(pid_, &status, WNOHANG); while (result < 0 && errno == EINTR);
        if (result == 0) {
            if (terminate) {
                if (pidfd_ < 0 || (syscall(SYS_pidfd_send_signal, pidfd_, SIGKILL, nullptr, 0) < 0 && errno != ESRCH))
                    ::kill(pid_, SIGKILL);
            }
            do result = waitpid(pid_, &status, 0); while (result < 0 && errno == EINTR);
        }
        if (result == pid_) status_ = status;
        pid_ = -1;
    }
    if (channel_ >= 0) ::close(channel_);
    if (pidfd_ >= 0) ::close(pidfd_);
    channel_ = pidfd_ = -1;
    pending_ = {};
    frames_.reset();
}

Failure Host::fail(Text code) {
    state_ = HostState::failed;
    reap(true);
    return Failure{code};
}

std::optional<Failure> Host::send_line(Text line) {
    while (!line.empty()) {
        if (Clock::now() >= deadline_) return fail("timeout");
        const auto n = send(channel_, line.data(), line.size(), MSG_DONTWAIT | MSG_NOSIGNAL);
        if (n > 0) line.remove_prefix(static_cast<std::size_t>(n));
        else if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            if (auto error = wait_for(channel_, POLLOUT, deadline_)) return fail(error->code);
        } else if (n == 0 || errno != EINTR) return fail("write");
    }
    return std::nullopt;
}

Event Host::receive() {
    bool partial = false;
    for (;;) {
        if (Clock::now() >= deadline_) return fail("timeout");
        if (pending_.empty()) {
            const auto n = recv(channel_, input_.data(), input_.size(), MSG_DONTWAIT);
            if (n < 0 && errno == EINTR) continue;
            if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
                if (!partial && state_ == HostState::ready) return NeedMore{};
                if (auto error = wait_for(channel_, POLLIN, deadline_)) return fail(error->code);
                continue;
            }
            if (n < 0) return fail("read");
            if (!n) {
                if (auto error = frames_->finish()) return fail(error->code);
                if (state_ == HostState::draining) return NeedMore{};
                return fail("eof");
            }
            pending_ = Text(input_.data(), static_cast<std::size_t>(n));
        }
        auto event = frames_->next(pending_);
        partial = std::holds_alternative<NeedMore>(event);
        if (partial || std::holds_alternative<Telemetry>(event)) continue;
        if (auto* error = std::get_if<Failure>(&event)) return fail(error->code);
        if (std::holds_alternative<Generate>(event) || std::holds_alternative<Admission>(event))
            return fail("direction");
        return event;
    }
}

std::variant<Started, Failure> Host::start(Dialect family, std::vector<std::string> argv, Timeout timeout) {
    if (pid_ > 0) return Failure{"busy"};
    if (!valid(timeout) || argv.empty() || !argv.front().starts_with('/')) return Failure{"arguments"};
    std::vector<char*> args;
    args.reserve(argv.size() + 1);
    for (auto& arg : argv) {
        if (arg.find('\0') != std::string::npos) return Failure{"arguments"};
        args.push_back(arg.data());
    }
    args.push_back(nullptr);
    deadline_ = Clock::now() + timeout;
    state_ = HostState::starting;
    status_.reset();
    int pair[2];
    if (socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, pair)) return fail("socket");
    channel_ = pair[0];
    pid_ = launch(pair[1], args.data());
    ::close(pair[1]);
    if (pid_ < 0) return fail("launch");
    ++epoch_.value;
    pidfd_ = static_cast<int>(syscall(SYS_pidfd_open, pid_, 0));
    if (pidfd_ < 0) return fail("pidfd");
    frames_.emplace(family);
    auto event = receive();
    if (auto* error = std::get_if<Failure>(&event)) return *error;
    ready_ = std::get<Ready>(event);
    if (ready_.multi) return fail("multi");
    state_ = HostState::ready;
    return Started{epoch_, ready_};
}

std::optional<Failure> Host::begin(Epoch epoch, Text command, Timeout timeout) {
    if (epoch != epoch_) return Failure{"stale"};
    if (state_ != HostState::ready) return Failure{"not-ready"};
    if (!valid(timeout) || !command.starts_with("GEN ") || !command.ends_with('\n') ||
        command.find('\n') != command.size() - 1) return Failure{"arguments"};
    deadline_ = Clock::now() + timeout;
    auto idle = receive();
    if (auto* error = std::get_if<Failure>(&idle)) return *error;
    Text bytes = command;
    auto event = frames_->next(bytes);
    if (auto* error = std::get_if<Failure>(&event)) return fail(error->code);
    state_ = HostState::generating;
    return send_line(command);
}

std::optional<Response> Host::next(Epoch epoch) {
    if (epoch != epoch_ || state_ != HostState::generating) return std::nullopt;
    auto event = receive();
    if (auto* error = std::get_if<Failure>(&event)) return Response{*error};
    if (auto* token = std::get_if<Token>(&event)) return Response{*token};
    state_ = HostState::ready;
    return Response{std::get<Done>(event)};
}

std::optional<Failure> Host::drain(Epoch epoch, Timeout timeout) {
    if (epoch != epoch_) return Failure{"stale"};
    if (state_ == HostState::ready) return std::nullopt;
    if (state_ != HostState::generating) return Failure{"inactive"};
    if (!valid(timeout)) return Failure{"arguments"};
    state_ = HostState::draining;
    deadline_ = Clock::now() + timeout;
    if (ready_.stop) {
        if (auto error = send_line("STOP\n")) return error;
    }
    for (;;) {
        auto event = receive();
        if (auto* error = std::get_if<Failure>(&event)) return *error;
        if (std::holds_alternative<Done>(event)) {
            state_ = HostState::ready;
            return std::nullopt;
        }
    }
}

std::optional<Failure> Host::close(Epoch epoch, Timeout timeout) {
    if (epoch != epoch_) return Failure{"stale"};
    if (pid_ < 0) return std::nullopt;
    if (!valid(timeout)) return Failure{"arguments"};
    deadline_ = Clock::now() + timeout;
    if (state_ == HostState::generating) {
        if (auto error = drain(epoch, timeout)) return error;
    }
    auto idle = receive();
    if (auto* error = std::get_if<Failure>(&idle)) return *error;
    state_ = HostState::draining;
    if (auto error = send_line("QUIT\n")) return error;
    shutdown(channel_, SHUT_WR);
    auto end = receive();
    if (auto* error = std::get_if<Failure>(&end)) return *error;
    if (auto error = wait_for(pidfd_, POLLIN, deadline_)) return fail(error->code);
    reap(false);
    if (!status_ || !WIFEXITED(*status_) || WEXITSTATUS(*status_)) return fail("exit");
    state_ = HostState::stopped;
    return std::nullopt;
}
}

#else

#include <fcntl.h>
#include <filesystem>
#include <iostream>
#include <span>

namespace {
using namespace cata::worker;
using namespace std::chrono_literals;
using Text = std::string_view;
constexpr Text request = "GEN 3 seed=17 top_k=8 5,6\n";
constexpr Text second = "GEN 1 8\n";

bool read_command(Text expected) {
    std::string line;
    return std::getline(std::cin, line) && !std::cin.eof() && line == expected.substr(0, expected.size() - 1);
}

int worker(Text mode) {
    if (fcntl(64, F_GETFD) != -1 || errno != EBADF) return 3;
    std::cout << "INFO engine=synthetic\n" << std::flush;
    pollfd input{STDIN_FILENO, POLLIN, 0};
    if (poll(&input, 1, mode == "timeout" ? 2000 : 0) != 0) return 4;
    if (mode == "multi") {
        std::cout << "READY 64 stop multi=2\n" << std::flush;
        return 0;
    }
    std::cout << "READY 64 stop hold holdb\n" << std::flush;
    if (!read_command(request)) return 5;
    std::cout << "PP 2 2 1.0 2000.0\nT 42\n" << std::flush;
    if (mode == "kill" || mode == "restart") std::raise(SIGKILL);
    if (mode == "fatal") {
        std::cout << "ERR fatal GPU error: synthetic\nDONE 1 2 0 0 stop 0 0 0\n" << std::flush;
        return 0;
    }
    if (mode == "stall") return read_command("QUIT\n") ? 0 : 6;
    if (mode == "disconnect" || mode == "stuck-drain") {
        if (!read_command("STOP\n")) return 7;
        if (mode == "stuck-drain") return read_command("QUIT\n") ? 0 : 8;
        std::cout << "T 99\nDONE 2 2 1 1 cancel 0 0 0\n" << std::flush;
    } else {
        std::cout << "T 7\nT 42\nDONE 3 2 1 2.5 length 0 0 0\n" << std::flush;
    }
    if (mode == "disconnect" || mode == "resident") {
        if (!read_command(second)) return 9;
        std::cout << "T 11\nDONE 1 1 0 0 stop 0 0 0\n" << std::flush;
    }
    return read_command("QUIT\n") ? 0 : 10;
}

bool completed(Host& host, Epoch epoch, Text command, std::span<const int> expected, Text reason,
               std::string* measure = nullptr) {
    if (host.begin(epoch, command, 2s) || host.state() != HostState::generating) return false;
    if (epoch.value > 1) {
        const Epoch stale{epoch.value - 1};
        if (host.next(stale)) return false;
        auto error = host.drain(stale, 2s);
        if (!error || error->code != "stale") return false;
    }
    if (measure) *measure += ".GEN";
    else std::cout << "GEN\n";
    for (int id : expected) {
        auto response = host.next(epoch);
        if (!response || !std::holds_alternative<Token>(*response)) return false;
        const auto actual = std::get<Token>(*response).id;
        if (actual != id) return false;
        if (measure) *measure += "." + std::to_string(actual);
        else std::cout << "T " << actual << '\n';
    }
    auto response = host.next(epoch);
    if (!response || !std::holds_alternative<Done>(*response)) return false;
    const auto& done = std::get<Done>(*response);
    if (!measure) std::cout << "DONE " << done.finish << '\n';
    return done.generated == expected.size() && done.finish == reason && !host.next(epoch) && host.state() == HostState::ready;
}

bool killed(const Host& host) {
    const auto status = host.wait_status();
    return host.state() == HostState::failed && status && WIFSIGNALED(*status) && WTERMSIG(*status) == SIGKILL;
}

bool probe(Text mode) {
    Host host;
    const auto self = std::filesystem::canonical("/proc/self/exe").string();
    const auto launch = [&](Text scenario) {
        return host.start(scenario == "multi" ? Dialect::dsv41 : Dialect::inkling,
                          {self, "--child", std::string(scenario)}, scenario == "timeout" ? 150ms : 2s);
    };
    if (fcntl(STDERR_FILENO, F_DUPFD, 64) != 64) return false;
    auto start = launch(mode);
    ::close(64);
    if (mode == "timeout" || mode == "multi") {
        const auto* error = std::get_if<Failure>(&start);
        if (!error || error->code != mode || !host.wait_status() || (mode == "timeout" && !killed(host))) return false;
        std::cout << "epoch=" << host.epoch().value << " " << error->code << " reaped\n";
        return true;
    }
    const auto* started = std::get_if<Started>(&start);
    if (!started || !started->capabilities.stop || !started->capabilities.hold_batch ||
        started->capabilities.context != 64 || host.state() != HostState::ready) return false;
    Epoch epoch = started->epoch;
    std::string measured;
    if (mode == "measure") measured = "READY";
    else std::cout << "epoch=" << epoch.value << " READY\n" << std::flush;
    if (mode == "reject") {
        for (Text bad : {"BGEN 0 1 2\n", "GEN 1 5\nQUIT\n", "GEN 1 5"}) {
            auto error = host.begin(epoch, bad, 2s);
            if (!error || error->code != "arguments") return false;
        }
        auto error = host.begin(epoch, "GEN 63 5,6\n", 2s);
        if (!error || error->code != "prompt" || !host.wait_status()) return false;
        std::cout << "rejected prompt reaped\n";
        return true;
    }
    if (mode == "kill" || mode == "restart" || mode == "fatal" || mode == "stall" ||
        mode == "disconnect" || mode == "stuck-drain") {
        if (host.begin(epoch, request, mode == "stall" ? 250ms : 2s)) return false;
        std::cout << "GEN\n" << std::flush;
        auto token = host.next(epoch);
        if (!token || !std::holds_alternative<Token>(*token) || std::get<Token>(*token).id != 42) return false;
        if (mode == "disconnect" || mode == "stuck-drain") {
            auto error = host.drain(epoch, mode == "stuck-drain" ? 150ms : 2s);
            if (mode == "stuck-drain") {
                if (!error || error->code != "timeout" || !killed(host) || host.next(epoch)) return false;
                std::cout << "drain timeout reaped\n";
                return true;
            }
            if (error || host.next(epoch) || host.drain(epoch, 2s)) return false;
            std::cout << "drained\n";
        } else {
            auto end = host.next(epoch);
            if (!end || !std::holds_alternative<Failure>(*end) || host.next(epoch) ||
                !host.wait_status() || host.state() != HostState::failed || host.close(epoch, 2s)) return false;
            const auto code = std::get<Failure>(*end).code;
            if (mode == "fatal" ? code != "fatal" : !killed(host) || code != (mode == "stall" ? "timeout" : "truncated"))
                return false;
            std::cout << "failure=" << code << " reaped\n";
            if (mode != "restart") return true;
            auto fresh = launch("example");
            auto* replacement = std::get_if<Started>(&fresh);
            if (!replacement || replacement->epoch == epoch || host.next(epoch)) return false;
            auto stale = host.close(epoch, 2s);
            if (!stale || stale->code != "stale") return false;
            epoch = replacement->epoch;
            std::cout << "epoch=" << epoch.value << " READY\n";
        }
    }
    constexpr std::array ids{42, 7, 42};
    if (mode != "disconnect") {
        if (!completed(host, epoch, request, ids, "length", mode == "measure" ? &measured : nullptr)) return false;
    }
    if (mode == "disconnect" || mode == "resident") {
        if (!completed(host, epoch, second, std::array{11}, "stop")) return false;
    }
    if (mode == "measure") std::cout << "done 1 0 " << measured << '\n' << std::flush;
    if (host.close(epoch, 2s) || host.close(epoch, 2s) || host.state() != HostState::stopped ||
        host.wait_status() != 0) return false;
    if (mode != "measure") std::cout << "exit=0 reaped\n";
    return static_cast<bool>(std::cout.flush());
}
}

int main(int argc, char** argv) {
    if (argc == 3 && Text(argv[1]) == "--child") return worker(argv[2]);
    if (argc != 2 || !Text(argv[1]).starts_with("--")) return 2;
    const auto mode = Text(argv[1]).substr(2);
    if (mode == "measure") {
        std::cout << "ready\n" << std::flush;
        char go[3];
        if (!std::cin.read(go, 3) || Text(go, 3) != "go\n") return 1;
    } else if (mode != "example" && mode != "kill" && mode != "restart" && mode != "timeout" &&
               mode != "disconnect" && mode != "stuck-drain" && mode != "stall" && mode != "resident" &&
               mode != "fatal" && mode != "reject" && mode != "multi") return 2;
    return probe(mode) ? 0 : 1;
}
#endif
