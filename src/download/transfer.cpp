#include <cata/transfer.hpp>

#include <cerrno>
#include <fcntl.h>
#include <limits>
#include <memory>
#include <string_view>
#include <sys/stat.h>
#include <unistd.h>
#include <utility>

namespace {
struct Fd {
    int value;
    explicit Fd(int fd) : value(fd) {}
    Fd(const Fd&) = delete;
    Fd& operator=(const Fd&) = delete;
    int finish() { return close(std::exchange(value, -1)); }
    ~Fd() { if (value >= 0) finish(); }
};
}

#ifndef CATA_TRANSFER_PROBE

#include <curl/curl.h>
#include <optional>
#include <sys/statvfs.h>

namespace cata::transfer {
namespace {

struct CurlRuntime {
    CURLcode status = curl_global_init(CURL_GLOBAL_DEFAULT);
    ~CurlRuntime() { if (status == CURLE_OK) curl_global_cleanup(); }
};

bool https(const std::string& url) {
    if (!url.starts_with("https://") || url.size() > 16384) return false;
    for (unsigned char ch : url) {
        if (ch <= ' ' || ch == 127 || ch == '\\') return false;
    }
    return true;
}

Error disk_error() {
    return errno == ENOSPC || errno == EDQUOT ? Error::no_space : Error::storage;
}

struct Sink {
    int fd;
    std::uint64_t limit;
    std::uint64_t written = 0;
    std::optional<Error> failure{};
    CURL* handle = nullptr;
    long status = 0;
};

size_t receive(char* data, size_t size, size_t count, void* context) {
    auto& sink = *static_cast<Sink*>(context);
    if (!sink.status && curl_easy_getinfo(sink.handle, CURLINFO_RESPONSE_CODE, &sink.status) != CURLE_OK)
        return 0;
    const size_t bytes = size * count;
    if (sink.status != 200) return bytes;
    if (bytes > sink.limit - sink.written) {
        sink.failure = Error::wrong_size;
        return 0;
    }
    for (size_t pos = 0; pos < bytes;) {
        auto n = write(sink.fd, data + pos, bytes - pos);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) {
            sink.failure = n == 0 ? Error::storage : disk_error();
            return 0;
        }
        pos += n;
        sink.written += n;
    }
    return bytes;
}

std::optional<Error> download(const Request& request, Sink& sink) {
    std::string url = request.https_url;
    curl_blob ca{const_cast<char*>(request.trusted_ca_pem.data()), request.trusted_ca_pem.size(), CURL_BLOB_NOCOPY};
    for (unsigned hop = 0; hop <= 5; ++hop) {
        std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> handle(curl_easy_init(), curl_easy_cleanup);
        if (!handle) return Error::transport;
        auto* client = handle.get();
        sink.handle = client;
        sink.status = 0;
        auto set = [client](CURLoption key, auto value) { return curl_easy_setopt(client, key, value) == CURLE_OK; };
        if (!set(CURLOPT_URL, url.c_str()) || !set(CURLOPT_PROTOCOLS_STR, "https") ||
            !set(CURLOPT_DISALLOW_USERNAME_IN_URL, 1L) || !set(CURLOPT_FOLLOWLOCATION, 0L) ||
            !set(CURLOPT_PROXY, "") || !set(CURLOPT_NOSIGNAL, 1L) ||
            !set(CURLOPT_SSL_VERIFYPEER, 1L) || !set(CURLOPT_SSL_VERIFYHOST, 2L) ||
            (ca.len && !set(CURLOPT_CAINFO_BLOB, &ca)) ||
            !set(CURLOPT_CONNECTTIMEOUT, 12L) || !set(CURLOPT_LOW_SPEED_LIMIT, 1L) ||
            !set(CURLOPT_LOW_SPEED_TIME, 60L) || !set(CURLOPT_BUFFERSIZE, 16384L) ||
            !set(CURLOPT_MAXFILESIZE_LARGE, static_cast<curl_off_t>(sink.limit)) ||
            !set(CURLOPT_WRITEFUNCTION, receive) || !set(CURLOPT_WRITEDATA, &sink)) return Error::transport;
        if (!hop && !request.bearer.empty() &&
            (!set(CURLOPT_HTTPAUTH, static_cast<long>(CURLAUTH_BEARER)) ||
             !set(CURLOPT_XOAUTH2_BEARER, request.bearer.c_str()))) return Error::transport;

        auto code = curl_easy_perform(client);
        if (sink.failure) return sink.failure;
        if (code == CURLE_FILESIZE_EXCEEDED) return Error::wrong_size;
        if (code == CURLE_URL_MALFORMAT || code == CURLE_LOGIN_DENIED) return Error::invalid;
        if (code != CURLE_OK || curl_easy_getinfo(client, CURLINFO_RESPONSE_CODE, &sink.status) != CURLE_OK)
            return Error::transport;
        switch (sink.status) {
            case 200:
                if (sink.written != sink.limit) return Error::wrong_size;
                return std::nullopt;
            case 301: case 302: case 303: case 307: case 308: {
                char* next = nullptr;
                if (curl_easy_getinfo(client, CURLINFO_REDIRECT_URL, &next) != CURLE_OK || !next)
                    return Error::response;
                url = next;
                if (!https(url)) return Error::invalid;
                break;
            }
            default: return Error::response;
        }
    }
    return Error::response;
}

}

Result stage(const Request& request) {
    const auto bytes = request.expected_bytes;
    if (!bytes || bytes > std::numeric_limits<curl_off_t>::max() || !https(request.https_url) ||
        request.bearer.size() > 8192 || request.bearer.find_first_not_of(
            "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~+/=") != std::string::npos ||
        !request.job.has_filename() || request.job.filename() == "." || request.job.filename() == ".." ||
        request.job.native().find('\0') != std::string::npos) return Error::invalid;

    Fd dir(open(request.job.c_str(), O_RDONLY | O_CLOEXEC | O_DIRECTORY | O_NOFOLLOW));
    struct stat info{};
    struct statvfs space{};
    if (dir.value < 0 || fstat(dir.value, &info) || info.st_uid != geteuid() ||
        (info.st_mode & 0777) != 0700 || fstatvfs(dir.value, &space) ||
        !space.f_frsize || (space.f_flag & ST_RDONLY)) return Error::storage;
    if ((bytes - 1) / space.f_frsize >= space.f_bavail) return Error::no_space;

    static const CurlRuntime runtime;
    if (runtime.status != CURLE_OK) return Error::transport;
    constexpr auto name = "payload.part";
    Fd file(openat(dir.value, name, O_WRONLY | O_CLOEXEC | O_CREAT | O_EXCL | O_NOFOLLOW, 0600));
    if (file.value < 0) return errno == EEXIST ? Error::occupied : disk_error();
    if (fchmod(file.value, 0600)) return Error::storage;
    Sink sink{file.value, bytes};
    if (auto failure = download(request, sink)) return *failure;
    if (fsync(file.value) || file.finish() || fsync(dir.value)) return disk_error();
    return Staged{request.job / name, sink.written};
}

}

#else

#include <algorithm>
#include <array>
#include <csignal>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <netinet/in.h>
#include <openssl/ec.h>
#include <openssl/pem.h>
#include <openssl/ssl.h>
#include <openssl/x509v3.h>
#include <poll.h>
#include <stdexcept>
#include <sys/eventfd.h>
#include <sys/socket.h>
#include <thread>

namespace {
using namespace cata::transfer;
namespace fs = std::filesystem;
using namespace std::string_literals;
constexpr size_t total = 16 * 1024 * 1024;
constexpr size_t piece = 16 * 1024;
constexpr auto canary = "c032.synthetic.only";

void require(bool ok) {
    if (!ok) throw std::runtime_error("fixture check failed");
}

template<auto release, class T>
auto owned(T* ptr) {
    require(ptr != nullptr);
    return std::unique_ptr<T, decltype(release)>(ptr, release);
}

auto certificate(EVP_PKEY* key, X509* issuer, EVP_PKEY* signer, bool mismatch) {
    auto cert = owned<X509_free>(X509_new());
    auto* x = cert.get();
    require(X509_set_version(x, 2) && ASN1_INTEGER_set(X509_get_serialNumber(x), issuer ? 2 : 1) &&
            X509_gmtime_adj(X509_getm_notBefore(x), -60) && X509_gmtime_adj(X509_getm_notAfter(x), 3600) &&
            X509_set_pubkey(x, key));
    auto subject = owned<X509_NAME_free>(X509_NAME_new());
    constexpr unsigned char leaf_name[] = "fixture";
    constexpr unsigned char root_name[] = "fixture root";
    require(X509_NAME_add_entry_by_txt(subject.get(), "CN", MBSTRING_ASC, issuer ? leaf_name : root_name, -1, -1, 0) &&
            X509_set_subject_name(x, subject.get()) &&
            X509_set_issuer_name(x, issuer ? X509_get_subject_name(issuer) : subject.get()));
    auto extension = [x](int id, const char* text) {
        auto value = owned<X509_EXTENSION_free>(X509V3_EXT_conf_nid(nullptr, nullptr, id, const_cast<char*>(text)));
        require(X509_add_ext(x, value.get(), -1));
    };
    extension(NID_basic_constraints, issuer ? "critical,CA:FALSE" : "critical,CA:TRUE");
    extension(NID_key_usage, issuer ? "critical,digitalSignature" : "critical,keyCertSign,cRLSign");
    if (issuer) {
        extension(NID_ext_key_usage, "serverAuth");
        extension(NID_subject_alt_name, mismatch ? "IP:127.0.0.2" : "IP:127.0.0.1");
    }
    require(X509_sign(x, signer, EVP_sha256()) > 0);
    return cert;
}

std::string setup_tls(SSL_CTX* context, bool mismatch) {
    auto root_key = owned<EVP_PKEY_free>(EVP_EC_gen("prime256v1"));
    auto root = certificate(root_key.get(), nullptr, root_key.get(), false);
    auto key = owned<EVP_PKEY_free>(EVP_EC_gen("prime256v1"));
    auto leaf = certificate(key.get(), root.get(), root_key.get(), mismatch);
    require(SSL_CTX_use_certificate(context, leaf.get()) && SSL_CTX_use_PrivateKey(context, key.get()));
    auto pem = owned<BIO_free>(BIO_new(BIO_s_mem()));
    require(PEM_write_bio_X509(pem.get(), root.get()));
    char* data = nullptr;
    auto length = BIO_get_mem_data(pem.get(), &data);
    require(length > 0);
    return {data, static_cast<size_t>(length)};
}

struct Listener {
    Fd socket_fd{socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0)};
    std::string address;
    Listener() {
        sockaddr_in local{};
        local.sin_family = AF_INET;
        local.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        socklen_t len = sizeof local;
        require(socket_fd.value >= 0 && !bind(socket_fd.value, reinterpret_cast<sockaddr*>(&local), len) &&
                !listen(socket_fd.value, 4) && !getsockname(socket_fd.value, reinterpret_cast<sockaddr*>(&local), &len));
        address = "127.0.0.1:" + std::to_string(ntohs(local.sin_port));
    }
};

void send_all(SSL* ssl, std::string_view text) {
    while (!text.empty()) {
        size_t n = 0;
        require(SSL_write_ex(ssl, text.data(), text.size(), &n) == 1 && n);
        text.remove_prefix(n);
    }
}

std::array<char, piece> block(size_t index) {
    std::array<char, piece> data;
    for (size_t i = 0; i < piece; ++i) data[i] = static_cast<char>(i + index);
    data[0] = static_cast<char>(index >> 8);
    return data;
}

struct Fixture {
    std::string_view mode;
    Listener origin, target;
    std::unique_ptr<SSL_CTX, decltype(&SSL_CTX_free)> tls = owned<SSL_CTX_free>(SSL_CTX_new(TLS_server_method()));
    std::string trust = setup_tls(tls.get(), mode == "wrong-host");
    Fd stop{eventfd(0, EFD_CLOEXEC)};
    unsigned connections = 0, requests = 0, credentials = 0, forwarded = 0;
    bool failed = false;

    void serve(bool redirected) {
        Fd peer(accept4((redirected ? target : origin).socket_fd.value, nullptr, nullptr, SOCK_CLOEXEC));
        timeval timeout{5, 0};
        require(peer.value >= 0 && !setsockopt(peer.value, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof timeout) &&
                !setsockopt(peer.value, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof timeout));
        ++connections;
        auto ssl = owned<SSL_free>(SSL_new(tls.get()));
        require(SSL_set_fd(ssl.get(), peer.value));
        if (SSL_accept(ssl.get()) != 1) {
            require(mode == "untrusted" || mode == "wrong-host");
            return;
        }
        std::string headers;
        while (headers.find("\r\n\r\n") == std::string::npos) {
            char data[2048];
            auto n = SSL_read(ssl.get(), data, sizeof data);
            if (n <= 0 && headers.empty() && (mode == "wrong-host" || mode == "untrusted")) return;
            require(n > 0 && headers.size() + n <= 16384);
            headers.append(data, n);
        }
        ++requests;
        require(headers.starts_with(redirected ? "GET /file " : "GET /start "));
        std::transform(headers.begin(), headers.end(), headers.begin(), [](unsigned char ch) {
            return ch >= 'A' && ch <= 'Z' ? ch + 'a' - 'A' : ch;
        });
        if (redirected) {
            if (headers.find("authorization:") != std::string::npos || headers.find(canary) != std::string::npos ||
                headers.find("cookie:") != std::string::npos || headers.find("referer:") != std::string::npos) ++forwarded;
        } else if (headers.find("\r\nauthorization: bearer "s + canary + "\r\n") != std::string::npos) ++credentials;

        if (!redirected && (mode == "redirect" || mode == "downgrade")) {
            auto location = (mode == "redirect" ? "https://" : "http://") + target.address + "/file";
            send_all(ssl.get(), "HTTP/1.1 302 Found\r\nLocation: " + location +
                     "\r\nSet-Cookie: fixture=private\r\nContent-Length: 4\r\nConnection: close\r\n\r\nskip");
        } else if (mode == "oversize") {
            send_all(ssl.get(), "HTTP/1.1 200 OK\r\nConnection: close\r\n\r\n123456789");
        } else if (mode == "reject") {
            send_all(ssl.get(), "HTTP/1.1 403 Forbidden\r\nContent-Length: 4\r\nConnection: close\r\n\r\nnope");
        } else {
            send_all(ssl.get(), "HTTP/1.1 200 OK\r\nContent-Length: " + std::to_string(total) +
                     "\r\nConnection: close\r\n\r\n");
            size_t length = mode == "interrupt" ? total / 2 : total;
            for (size_t offset = 0; offset < length; offset += piece) {
                auto data = block(offset / piece);
                send_all(ssl.get(), {data.data(), data.size()});
            }
        }
        SSL_shutdown(ssl.get());
    }

    Result run(const fs::path& job) {
        require(stop.value >= 0);
        Request req{job, "https://" + origin.address + "/start", total, canary, trust};
        if (mode == "deny") req.expected_bytes = std::numeric_limits<std::int64_t>::max();
        if (mode == "oversize") req.expected_bytes = 8;
        if (mode == "untrusted") req.trusted_ca_pem.clear();
        if (mode == "http") req.https_url = "http://" + origin.address + "/start";
        std::jthread server([this](std::stop_token token) {
            std::stop_callback wake(token, [this] { eventfd_write(stop.value, 1); });
            pollfd fds[] = {{origin.socket_fd.value, POLLIN, 0}, {target.socket_fd.value, POLLIN, 0}, {stop.value, POLLIN, 0}};
            try {
                for (;;) {
                    auto n = poll(fds, 3, -1);
                    if (n < 0 && errno == EINTR) continue;
                    require(n > 0);
                    if (fds[0].revents) serve(false);
                    if (fds[1].revents) serve(true);
                    if (fds[2].revents) return;
                }
            } catch (const std::exception&) { failed = true; }
        });
        auto result = stage(req);
        server.request_stop();
        server.join();
        require(!failed);
        return result;
    }
};

void observe(const fs::path& path, size_t length) {
    struct stat info{};
    require(!lstat(path.c_str(), &info) && S_ISREG(info.st_mode) && (info.st_mode & 0777) == 0600 &&
            info.st_nlink == 1 && info.st_uid == geteuid() && static_cast<size_t>(info.st_size) == length);
    std::ifstream input(path, std::ios::binary);
    for (size_t pos = 0; pos < length; pos += piece) {
        std::array<char, piece> data;
        require(input.read(data.data(), data.size()).good() && data == block(pos / piece));
    }
    require(input.peek() == EOF && input.eof() && !input.bad());
}

int measure(std::string_view mode) {
    if (mode != "both" && mode != "fetch" && mode != "observe") return 2;
    char temp[] = ".cata-tmp-XXXXXXXXXX";
    require(mkdtemp(temp) != nullptr);
    struct Job {
        fs::path path;
        ~Job() { unlink((path / "payload.part").c_str()); rmdir(path.c_str()); }
    } job{temp};
    Fixture fixture{"fetch"};
    auto fetch = [&] {
        auto result = fixture.run(job.path);
        auto* staged = std::get_if<Staged>(&result);
        require(staged && staged->partial == job.path / "payload.part" && staged->bytes == total &&
                fixture.connections == 1 && fixture.requests == 1 && fixture.credentials == 1);
        return *staged;
    };
    Staged file{};
    if (mode == "observe") file = fetch();
    std::cout << "ready" << std::endl;
    char input[3];
    if (!std::cin.read(input, sizeof input) || std::string_view(input, sizeof input) != "go\n") return 2;
    if (mode != "observe") file = fetch();
    if (mode != "fetch") observe(file.partial, file.bytes);
    std::cout << "done " << file.bytes << " 0 staged." << file.bytes << std::endl;
    if (mode == "fetch") observe(file.partial, file.bytes);
    return std::cout ? 0 : 5;
}

int probe(std::string_view mode, const fs::path& job) {
    constexpr std::string_view modes[] = {"fetch", "redirect", "deny", "interrupt", "wrong-host", "untrusted",
                                          "downgrade", "http", "oversize", "reject"};
    if (std::find(std::begin(modes), std::end(modes), mode) == std::end(modes)) return 2;
    Fixture fixture{mode};
    auto result = fixture.run(job);
    if (auto* staged = std::get_if<Staged>(&result)) {
        require(staged->partial == job / "payload.part" && staged->bytes == total);
        observe(staged->partial, total);
        std::cout << "staged " << staged->bytes;
    } else {
        switch (std::get<Error>(result)) {
            case Error::invalid: std::cout << "invalid"; break;
            case Error::storage: std::cout << "storage"; break;
            case Error::no_space: std::cout << "no_space"; break;
            case Error::occupied: std::cout << "occupied"; break;
            case Error::transport:
                if (mode == "interrupt") observe(job / "payload.part", total / 2);
                std::cout << "transport";
                break;
            case Error::response: std::cout << "response"; break;
            case Error::wrong_size: std::cout << "wrong_size"; break;
        }
    }
    std::cout << " connections=" << fixture.connections << " requests=" << fixture.requests
              << " authorized=" << fixture.credentials << " forwarded=" << fixture.forwarded << '\n';
    return std::holds_alternative<Staged>(result) && std::cout ? 0 : 5;
}
}

int main(int argc, char** argv) try {
    std::signal(SIGPIPE, SIG_IGN);
    unsetenv("SSLKEYLOGFILE");
    if (argc < 2 || argc > 3) return 2;
    std::string_view mode = argv[1];
    if (mode == "--measure") return measure(argc == 3 ? argv[2] : "both");
    if (argc != 3) return 2;
    return probe(mode, argv[2]);
} catch (const std::exception&) {
    std::cerr << "Fixture check failed\n";
    return 1;
}

#endif
