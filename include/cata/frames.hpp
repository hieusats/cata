#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>
#include <variant>

namespace cata::worker {

enum class Dialect { inkling, program, qwen36, q4lite, hy4, ling32, nemochonk, glimmer, dsv41, split };
std::optional<Dialect> dialect(std::string_view name);

struct Ready {
    unsigned context = 0;
    bool stop = false, hold = false, hold_batch = false;
    unsigned multi = 0;
};

struct Solo {};
struct Slot { unsigned index; };
struct Request { std::uint64_t id; };
using Route = std::variant<Solo, Slot, Request>;

struct Generate {
    Route route;
    unsigned limit = 0, prompt = 0;
    std::optional<std::uint64_t> seed;
    std::optional<unsigned> top_k;
    std::string_view ids;
};
struct Token { Route route; int id; };
struct Admission { Slot slot; bool continues; };
struct Telemetry { std::string_view name, fields; };
struct Drafts { std::uint64_t accepted, offered; };
struct Cache { std::uint64_t hits, lookups; };
struct Reads { std::uint64_t ram, files; double megabytes; unsigned prompt; std::uint64_t offloaded; };
struct Done {
    Route route;
    unsigned generated = 0, prompt = 0;
    double prompt_ms = 0, decode_ms = 0;
    std::string_view finish;
    std::optional<Drafts> drafts, predictions;
    std::optional<unsigned> reused;
    std::optional<Cache> cache;
    std::optional<Reads> reads;
    std::optional<std::uint64_t> chunk, experts_streamed;
};
struct NeedMore {};
struct Failure { std::string_view code; };
using Event = std::variant<NeedMore, Ready, Generate, Token, Done, Admission, Telemetry, Failure>;

class Frames {
public:
    static constexpr std::size_t max_line = 65536;
    explicit Frames(Dialect family) : family_(family) {}
    [[nodiscard]] Event next(std::string_view& bytes);
    [[nodiscard]] std::optional<Failure> finish();

private:
    struct Turn {
        unsigned limit, prompt, emitted;
        Route route;
    };
    enum class Phase { starting, ready, closed, failed };
    Event parse(std::string_view line);
    Event generate(std::string_view fields, bool batch);
    Event complete(Turn& turn, std::string_view fields, bool batch_end);
    Turn* request(std::uint64_t id);
    Failure fail(std::string_view code);

    Dialect family_;
    Phase phase_ = Phase::starting;
    Failure failure_{};
    Ready ready_;
    std::array<char, max_line> buffer_;
    std::size_t used_ = 0;
    std::optional<Turn> control_;
    std::optional<Done> admission_;
    std::array<std::optional<Turn>, 64> slots_;
    std::array<std::optional<Turn>, 8> requests_;
};

}
