#pragma once

#include "cata/frames.hpp"

#include <chrono>
#include <string>
#include <vector>

namespace cata::worker {

struct Epoch {
    std::uint64_t value;
    bool operator==(const Epoch&) const = default;
};

enum class HostState { stopped, starting, ready, generating, draining, failed };
struct Started { Epoch epoch; Ready capabilities; };
using Response = std::variant<Token, Done, Failure>;

class Host {
public:
    using Timeout = std::chrono::milliseconds;
    Host() = default;
    Host(const Host&) = delete;
    Host& operator=(const Host&) = delete;
    ~Host();

    [[nodiscard]] std::variant<Started, Failure> start(Dialect family, std::vector<std::string> argv, Timeout timeout);
    [[nodiscard]] std::optional<Failure> begin(Epoch epoch, std::string_view command, Timeout timeout);
    [[nodiscard]] std::optional<Response> next(Epoch epoch);
    [[nodiscard]] std::optional<Failure> drain(Epoch epoch, Timeout timeout);
    [[nodiscard]] std::optional<Failure> close(Epoch epoch, Timeout timeout);
    HostState state() const { return state_; }
    Epoch epoch() const { return epoch_; }
    std::optional<int> wait_status() const { return status_; }

private:
    using Clock = std::chrono::steady_clock;
    void reap(bool terminate);
    Failure fail(std::string_view code);
    std::optional<Failure> send_line(std::string_view line);
    Event receive();

    HostState state_ = HostState::stopped;
    Epoch epoch_{0};
    int pid_ = -1, pidfd_ = -1, channel_ = -1;
    std::optional<int> status_;
    Clock::time_point deadline_;
    Ready ready_;
    std::optional<Frames> frames_;
    std::array<char, 4096> input_;
    std::string_view pending_;
};

}
