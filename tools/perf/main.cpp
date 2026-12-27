#include <algorithm>
#include <array>
#include <cerrno>
#include <charconv>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <thread>
#include <vector>

#include <poll.h>
#include <sched.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <unistd.h>

namespace {
using namespace std::chrono;
using namespace std::string_view_literals;
using Clock = steady_clock;
using Instant = Clock::time_point;
using std::cout;
using std::string_view;

constexpr auto schedule = "AB" "ABBA" "ABBA" "ABBA"sv;
constexpr auto usage =
    "Usage: cata-measure --delay-100ms |\n"
    "  --base PATH --head PATH [--base-arg ARG]... [--head-arg ARG]...\n"
    "  --base-revision SHA1 --head-revision SHA1 --fixture SHA256\n"
    "  (--expect TOKEN | --expect-line TEXT) [--allow-missing-base]\n"
    "Both modes: [--timeout-ms N] [--base-model SHA256 --head-model SHA256]\n";

struct Probe {
    char* path = nullptr;
    std::vector<char*> args;
    string_view revision, model;
};

struct Config {
    Probe base, head;
    milliseconds timeout{3000};
    string_view fixture, expected;
    bool line = false;
    bool allow_missing = false;
    bool delay = false;
};

bool number(string_view text, unsigned& result) {
    const auto end = text.data() + text.size();
    const auto [p, ec] = std::from_chars(text.data(), end, result);
    return ec == std::errc{} && p == end;
}

bool token(string_view text) {
    return !text.empty() && text.size() <= 128 &&
        text.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._:-") == string_view::npos;
}

Config parse(int argc, char** argv) {
    Config c;
    std::vector<string_view> seen;
    for (int i = 1; i < argc; ++i) {
        const string_view flag = argv[i];
        if (flag != "--base-arg" && flag != "--head-arg") {
            if (std::ranges::find(seen, flag) != seen.end()) throw std::invalid_argument("duplicate option");
            seen.push_back(flag);
        }
        if (flag == "--delay-100ms") { c.delay = true; continue; }
        if (flag == "--allow-missing-base") { c.allow_missing = true; continue; }
        if (++i == argc) throw std::invalid_argument("missing option value");
        char* value = argv[i];
        auto digest = [value](size_t size) {
            const string_view text = value;
            if (text.size() != size || text.find_first_not_of("0123456789abcdef") != string_view::npos)
                throw std::invalid_argument("invalid lowercase hex digest");
            return text;
        };
        if (flag == "--base") c.base.path = value;
        else if (flag == "--head") c.head.path = value;
        else if (flag == "--base-arg") c.base.args.push_back(value);
        else if (flag == "--head-arg") c.head.args.push_back(value);
        else if (flag == "--base-model") c.base.model = digest(64);
        else if (flag == "--head-model") c.head.model = digest(64);
        else if (flag == "--base-revision") c.base.revision = digest(40);
        else if (flag == "--head-revision") c.head.revision = digest(40);
        else if (flag == "--fixture") c.fixture = digest(64);
        else if (flag == "--expect" || flag == "--expect-line") {
            c.line = flag == "--expect-line";
            const string_view text = value;
            if (!c.expected.empty() || text.empty() || text.size() > 4095 ||
                text.find_first_of("\r\n") != string_view::npos || (!c.line && !token(text)))
                throw std::invalid_argument("specify one nonempty expected result");
            c.expected = text;
        } else if (flag == "--timeout-ms") {
            unsigned ms;
            if (!number(value, ms) || ms == 0 || ms > 3600000) throw std::invalid_argument("invalid timeout");
            c.timeout = milliseconds(ms);
        } else throw std::invalid_argument("unknown option");
    }
    if (c.base.model.empty() != c.head.model.empty()) throw std::invalid_argument("supply both model digests");
    if (c.delay) {
        if (c.base.path || c.head.path || !c.base.args.empty() || !c.head.args.empty() || c.allow_missing ||
            !c.expected.empty() || !c.fixture.empty() || !c.base.revision.empty() || !c.head.revision.empty())
            throw std::invalid_argument("delay and external probes are exclusive");
        c.expected = "delay-100ms";
    } else {
        if (c.expected.empty() || c.fixture.empty()) throw std::invalid_argument("missing fixture or expected result");
        for (auto* p : {&c.base, &c.head}) {
            if (!p->path || !*p->path || p->revision.empty()) throw std::invalid_argument("missing path or revision");
            p->args.insert(p->args.begin(), p->path);
            p->args.push_back(nullptr);
        }
    }
    return c;
}

int delay_probe() {
    cout << "ready\n" << std::flush;
    std::string request;
    if (!std::getline(std::cin, request) || request != "go") return 1;
    std::this_thread::sleep_for(100ms);
    cout << "done 1 0 delay-100ms\n";
    return cout.flush() ? 0 : 1;
}

enum class Outcome { completed, absent, timeout, failed, missing, malformed, wrong_output };
constexpr std::array outcomes{"completed", "absent", "timeout", "failed", "missing_completion", "malformed", "wrong_output"};

struct Trial {
    char side;
    double load;
    Instant launch{}, finish{};
    std::optional<Instant> submit, response;
    Outcome outcome = Outcome::missing;
    unsigned work = 0;
    std::optional<unsigned> retries;
    int status = 0;
    rusage resources{};

    double wall_ms() const { return duration<double, std::milli>(finish - launch).count(); }
    double action_ms() const { return duration<double, std::milli>(*response - *submit).count(); }
};

Outcome completion(const Config& c, Trial& trial, string_view line) {
    if (c.line) {
        if (line != c.expected) return Outcome::wrong_output;
        trial.work = static_cast<unsigned>(line.size());
    } else {
        if (!line.starts_with("done ")) return Outcome::malformed;
        line.remove_prefix(5);
        auto field = [&line](unsigned& value) {
            const auto space = line.find(' ');
            if (space == string_view::npos || !number(line.substr(0, space), value)) return false;
            line.remove_prefix(space + 1);
            return true;
        };
        unsigned units, retries;
        if (!field(units) || !units || !field(retries) || !token(line)) return Outcome::malformed;
        trial.retries = retries;
        if (line != c.expected) return Outcome::wrong_output;
        trial.work = units;
    }
    return Outcome::completed;
}

[[noreturn]] void system_failure(const char* operation) {
    throw std::system_error(errno, std::generic_category(), operation);
}

struct Child {
    pid_t pid;
    int channel;
    int pidfd = -1;

    void stop() const {
        kill(-pid, SIGKILL);
        kill(pid, SIGKILL);
    }
    ~Child() {
        if (pid > 0) {
            stop();
            while (waitpid(pid, nullptr, 0) < 0 && errno == EINTR) {}
        }
        close(channel);
        if (pidfd >= 0) close(pidfd);
    }
};

void observe(Child& child, const Config& c, Trial& trial) {
    const auto deadline = trial.launch + c.timeout;
    pollfd fds[]{{child.channel, POLLIN, 0}, {child.pidfd, POLLIN, 0}};
    std::array<char, 4097> buffer;
    size_t used = 0;
    while (true) {
        const auto remaining = ceil<milliseconds>(deadline - Clock::now()).count();
        if (remaining <= 0) { trial.outcome = Outcome::timeout; return; }
        if (poll(fds, 2, static_cast<int>(remaining)) < 0) {
            if (errno == EINTR) continue;
            system_failure("poll");
        }
        if (Clock::now() >= deadline) { trial.outcome = Outcome::timeout; return; }
        if (fds[0].fd >= 0 && (fds[0].revents || fds[1].revents)) {
            const auto n = recv(child.channel, buffer.data() + used, buffer.size() - used, MSG_DONTWAIT);
            const auto received = Clock::now();
            if (n < 0 && errno == EINTR) continue;
            if (n < 0 && errno == EAGAIN) {
                if (!fds[1].revents) continue;
                trial.outcome = Outcome::malformed;
                return;
            }
            if (n < 0 && errno != ECONNRESET) system_failure("recv");
            if (n <= 0) {
                fds[0].fd = -1;
                if (used || n < 0) trial.outcome = Outcome::malformed;
            } else {
                used += static_cast<size_t>(n);
                const string_view bytes(buffer.data(), used);
                const auto newline = bytes.find('\n');
                if (trial.response || used == buffer.size() || (newline != string_view::npos && newline + 1 != used)) {
                    trial.outcome = Outcome::malformed;
                    return;
                }
                if (newline == string_view::npos) continue;
                const auto line = bytes.substr(0, newline);
                if (!trial.submit) {
                    if (line != "ready") { trial.outcome = Outcome::malformed; return; }
                    trial.submit = Clock::now();
                    if (send(child.channel, "go\n", 3, MSG_NOSIGNAL) != 3) { trial.outcome = Outcome::failed; return; }
                } else {
                    trial.response = received;
                    trial.outcome = completion(c, trial, line);
                }
                used = 0;
                continue;
            }
        }
        if (fds[1].revents) return;
    }
}

Trial measure(const Config& c, char side) {
    Trial t{};
    t.side = side;
    if (getloadavg(&t.load, 1) != 1) throw std::runtime_error("host load unavailable");
    const auto& probe = side == 'A' ? c.base : c.head;
    if (side == 'A' && c.allow_missing) {
        struct stat info{};
        t.launch = Clock::now();
        if (lstat(probe.path, &info) == -1 && errno == ENOENT) {
            t.finish = Clock::now();
            t.outcome = Outcome::absent;
            return t;
        }
    }
    int sockets[2];
    if (socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, sockets)) system_failure("socketpair");
    t.launch = Clock::now();
    if (c.line) t.submit = t.launch;
    const pid_t pid = fork();
    if (pid < 0) system_failure("fork");
    if (pid == 0) {
        close(sockets[0]);
        if (setpgid(0, 0) || dup2(sockets[1], STDIN_FILENO) < 0 || dup2(sockets[1], STDOUT_FILENO) < 0) _exit(126);
        close(sockets[1]);
        if (c.delay) execl("/proc/self/exe", "cata-measure", "--delay-probe", static_cast<char*>(nullptr));
        else execv(probe.path, probe.args.data());
        _exit(127);
    }
    close(sockets[1]);
    Child child{pid, sockets[0]};
    child.pidfd = static_cast<int>(syscall(SYS_pidfd_open, pid, 0));
    if (child.pidfd < 0) system_failure("pidfd_open");
    if (c.line) shutdown(child.channel, SHUT_WR);
    observe(child, c, t);
    child.stop();
    while (wait4(pid, &t.status, 0, &t.resources) < 0) {
        if (errno != EINTR) system_failure("wait4");
    }
    child.pid = -1;
    t.finish = Clock::now();
    if (t.outcome != Outcome::timeout && t.outcome != Outcome::malformed &&
        (!WIFEXITED(t.status) || WEXITSTATUS(t.status) != 0)) t.outcome = Outcome::failed;
    return t;
}

struct Summary {
    unsigned attempts{}, failures{}, timeouts{}, absent{};
    unsigned long long work{}, retries{};
    std::vector<double> actions, walls, detections;

    void add(const Trial& t) {
        ++attempts;
        retries += t.retries.value_or(0);
        if (t.outcome == Outcome::completed) {
            work += t.work;
            actions.push_back(t.action_ms());
            walls.push_back(t.wall_ms());
        } else if (t.outcome == Outcome::absent) {
            ++absent;
            detections.push_back(t.wall_ms());
        } else {
            ++failures;
            if (t.outcome == Outcome::timeout) ++timeouts;
        }
    }
};

double median(const std::vector<double>& sorted) {
    return (sorted[(sorted.size() - 1) / 2] + sorted[sorted.size() / 2]) / 2;
}

void stats(std::vector<double>& values) {
    if (values.empty()) { cout << "null"; return; }
    std::ranges::sort(values);
    cout << "{\"min\":" << values.front() << ",\"median\":" << median(values) << ",\"max\":" << values.back() << '}';
}

void summary(Summary& s) {
    cout << "{\"attempted\":" << s.attempts << ",\"completed\":" << s.actions.size()
         << ",\"failed\":" << s.failures << ",\"timeouts\":" << s.timeouts << ",\"absent\":" << s.absent
         << ",\"useful_work\":" << s.work << ",\"reported_retries\":" << s.retries << ",\"action_ms\":";
    stats(s.actions);
    cout << ",\"end_to_end_ms\":";
    stats(s.walls);
    cout << ",\"absence_ms\":";
    stats(s.detections);
    cout << '}';
}

void json_text(string_view value) {
    if (value.empty()) { cout << "null"; return; }
    cout << '"';
    for (unsigned char ch : value) {
        if (ch < 32 || ch >= 127) cout << '?';
        else {
            if (ch == '"' || ch == '\\') cout << '\\';
            cout << ch;
        }
    }
    cout << '"';
}

void host() {
    utsname os{};
    cpu_set_t cpus;
    if (uname(&os) || sched_getaffinity(0, sizeof(cpus), &cpus)) system_failure("host fingerprint");
    cout << "{\"kernel\":";
    json_text(os.release);
    cout << ",\"arch\":";
    json_text(os.machine);
    cout << ",\"compiler\":";
    json_text(__VERSION__);
    cout << ",\"affinity\":[";
    bool first = true;
    for (int i = 0; i < CPU_SETSIZE; ++i) {
        if (!CPU_ISSET(i, &cpus)) continue;
        if (!first) cout << ',';
        cout << i;
        first = false;
    }
    cout << "]}";
}

void timestamp(std::optional<Instant> time) {
    if (time) cout << duration_cast<nanoseconds>(time->time_since_epoch()).count();
    else cout << "null";
}

void raw(const Trial& t, size_t index) {
    cout << "{\"side\":\"" << (t.side == 'A' ? "base" : "head") << "\",\"warmup\":" << (index < 2)
         << ",\"status\":\"" << outcomes[static_cast<size_t>(t.outcome)] << "\",\"load1\":" << t.load
         << ",\"launch_ns\":";
    timestamp(t.launch);
    cout << ",\"submit_ns\":";
    timestamp(t.submit);
    cout << ",\"response_ns\":";
    timestamp(t.response);
    cout << ",\"finish_ns\":";
    timestamp(t.finish);
    cout << ",\"end_to_end_ms\":" << t.wall_ms() << ",\"action_ms\":";
    if (t.outcome == Outcome::completed) cout << t.action_ms(); else cout << "null";
    cout << ",\"useful_work\":" << (t.outcome == Outcome::completed ? t.work : 0) << ",\"retries\":";
    if (t.retries) cout << *t.retries; else cout << "null";
    cout << ",\"child\":";
    if (t.outcome == Outcome::absent) cout << "null";
    else {
        auto micros = [](timeval time) { return time.tv_sec * 1000000LL + time.tv_usec; };
        const auto user = micros(t.resources.ru_utime), system = micros(t.resources.ru_stime);
        cout << "{\"exit_code\":";
        if (WIFEXITED(t.status)) cout << WEXITSTATUS(t.status); else cout << "null";
        cout << ",\"signal\":";
        if (WIFSIGNALED(t.status)) cout << WTERMSIG(t.status); else cout << "null";
        cout << ",\"user_us\":" << user << ",\"system_us\":" << system
             << ",\"cpu_cores\":" << (user + system) / (1000.0 * t.wall_ms())
             << ",\"max_rss_kib\":" << t.resources.ru_maxrss << '}';
    }
    cout << '}';
}

bool report(const Config& c, const std::array<Trial, schedule.size()>& trials) {
    Summary base, head;
    string_view reason;
    if (c.base.model != c.head.model) reason = "model_mismatch";
    unsigned units = 0;
    const bool absent = trials.front().outcome == Outcome::absent;
    cout << std::boolalpha << std::setprecision(15) << "{\"version\":1,\"exploratory\":true,\"host\":";
    host();
    cout << ",\"mode\":\"" << (c.delay ? "delay-100ms" : c.line ? "line" : "probe")
         << "\",\"timeout_ms\":" << c.timeout.count() << ",\"fixture\":";
    json_text(c.fixture);
    cout << ",\"base_revision\":";
    json_text(c.base.revision);
    cout << ",\"head_revision\":";
    json_text(c.head.revision);
    cout << ",\"base_model\":";
    json_text(c.base.model);
    cout << ",\"head_model\":";
    json_text(c.head.model);
    cout << ",\"trials\":[";
    for (size_t i = 0; i < trials.size(); ++i) {
        const auto& t = trials[i];
        if (i) cout << ',';
        raw(t, i);
        if (i >= 2) (t.side == 'A' ? base : head).add(t);
        if (!reason.empty()) continue;
        if (t.side == 'A' && absent != (t.outcome == Outcome::absent)) reason = "inconsistent_base";
        else if (t.outcome == Outcome::completed) {
            if (units && units != t.work) reason = "work_mismatch";
            units = t.work;
        } else if (t.outcome != Outcome::absent) reason = outcomes[static_cast<size_t>(t.outcome)];
    }
    cout << "],\"base\":";
    summary(base);
    cout << ",\"head\":";
    summary(head);
    const bool valid = reason.empty();
    const bool comparable = valid && !absent;
    cout << ",\"valid\":" << valid << ",\"reason\":";
    json_text(valid && absent ? "base_absent"sv : reason);
    cout << ",\"ratio\":";
    if (comparable) cout << median(head.actions) / median(base.actions); else cout << "null";
    cout << ",\"end_to_end_ratio\":";
    if (comparable) cout << median(head.walls) / median(base.walls); else cout << "null";
    cout << "}\n";
    if (!cout.flush()) throw std::runtime_error("cannot write report");
    return valid;
}
}

int main(int argc, char** argv) try {
    if (argc == 2 && argv[1] == "--help"sv) { cout << usage; return 0; }
    if (argc == 2 && argv[1] == "--delay-probe"sv) return delay_probe();
    const auto config = parse(argc, argv);
    std::array<Trial, schedule.size()> trials;
    for (size_t i = 0; i < schedule.size(); ++i) trials[i] = measure(config, schedule[i]);
    return report(config, trials) ? 0 : 1;
} catch (const std::invalid_argument& error) {
    std::cerr << error.what() << '\n' << usage;
    return 2;
} catch (const std::exception& error) {
    std::cerr << "cata-measure: " << error.what() << '\n';
    return 2;
}
