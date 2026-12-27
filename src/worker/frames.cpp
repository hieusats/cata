#include "cata/frames.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <type_traits>

#ifndef CATA_FRAME_PROBE

namespace cata::worker {
namespace {
using Text = std::string_view;
using Count = std::uint64_t;

struct Layout {
    Dialect family;
    Text name;
    std::array<unsigned, 3> widths;
    bool batch;
};
constexpr Layout layouts[] = {
    {Dialect::inkling, "inkling", {8}, true},
    {Dialect::program, "program", {15, 20}, true},
    {Dialect::qwen36, "qwen36", {15}, true},
    {Dialect::q4lite, "q4lite", {10}, true},
    {Dialect::hy4, "hy4", {5, 8}, false},
    {Dialect::ling32, "ling32", {10}, false},
    {Dialect::nemochonk, "nemochonk", {10, 12}, false},
    {Dialect::glimmer, "glimmer", {8, 15}, true},
    {Dialect::dsv41, "dsv41", {10}, false},
    {Dialect::split, "split", {8}, true},
};

const Layout& layout(Dialect family) {
    return *std::ranges::find(layouts, family, &Layout::family);
}

Text take(Text& rest, char separator = ' ') {
    const auto at = rest.find(separator);
    const Text value = rest.substr(0, at);
    rest.remove_prefix(at == Text::npos ? rest.size() : at + 1);
    return value;
}

template<class T>
bool number(Text field, T& out) {
    if (field.empty() || field.front() == '-') return false;
    const auto end = field.data() + field.size();
    const auto [pos, error] = std::from_chars(field.data(), end, out);
    if (error != std::errc{} || pos != end) return false;
    if constexpr (std::is_floating_point_v<T>) return std::isfinite(out);
    return true;
}

template<class... T>
bool read(Text& rest, T&... values) {
    return (number(take(rest), values) && ...);
}

template<class T>
bool once(Text field, std::optional<T>& target) {
    return !target && number(field, target.emplace());
}

bool token_list(Text ids, unsigned& count) {
    if (ids.empty() || ids.back() == ',') return false;
    while (!ids.empty()) {
        int id;
        if (!number(take(ids, ','), id)) return false;
        ++count;
    }
    return true;
}

bool capabilities(Text fields, Dialect family, Ready& ready) {
    if (!read(fields, ready.context) || !ready.context) return false;
    while (!fields.empty()) {
        const Text key = take(fields);
        if (key == "stop" && !ready.stop) ready.stop = true;
        else if (key == "hold" && !ready.hold) ready.hold = true;
        else if (key == "holdb" && !ready.hold_batch) ready.hold_batch = true;
        else if (family == Dialect::dsv41 && key.starts_with("multi=") && !ready.multi) {
            if (!number(key.substr(6), ready.multi) || ready.multi < 2 || ready.multi > 8) return false;
        } else return false;
    }
    return !ready.hold_batch || ready.hold;
}

bool sample(Text name, Text fields, Dialect family) {
    Count a, b, c, d;
    if (name == "BSTAT") {
        return read(fields, a, b, c, d) && fields.empty() && a && a <= 999999999 &&
               b <= 8 * a && c && c <= b && d && d <= 86400000;
    }
    if (name == "PSTAT") {
        if (!read(fields, a, b) || a < 2 || a > 16 || !b || b > 86400000000ULL) return false;
        for (Count i = 0; i < a; ++i) if (!read(fields, c) || c > b) return false;
        return fields.empty();
    }
    if (name == "RESUME") return read(fields, a) && fields.empty();
    if (name == "NOTE") return !fields.empty();
    if (name == "PP") {
        double ms, rate;
        if (!read(fields, a, b, ms, rate) || a > b) return false;
        if (family == Dialect::dsv41 && !fields.empty() && (!read(fields, c) || c > b)) return false;
        return fields.empty();
    }
    if (fields.empty()) return false;
    while (!fields.empty()) {
        Text pair = take(fields);
        const Text key = take(pair, '=');
        double value;
        if (key.empty() || pair.empty() || (name == "STAT" && !number(pair, value))) return false;
    }
    return true;
}

bool tail(Text fields, Dialect family, Done& done) {
    unsigned width = 5;
    if (!fields.empty()) {
        auto& drafts = done.drafts.emplace();
        auto& reused = done.reused.emplace();
        if (!read(fields, drafts.accepted, drafts.offered, reused) ||
            drafts.accepted > drafts.offered || reused > done.prompt) return false;
        width = 8;
    }
    if (!fields.empty()) {
        auto& cache = done.cache.emplace();
        if (!read(fields, cache.hits, cache.lookups) || cache.hits > cache.lookups) return false;
        width = 10;
    }
    if (!fields.empty() && family == Dialect::nemochonk) {
        auto& predictions = done.predictions.emplace();
        if (!read(fields, predictions.offered, predictions.accepted) || predictions.accepted > predictions.offered) return false;
        width = 12;
    } else if (!fields.empty()) {
        auto& reads = done.reads.emplace();
        if (!read(fields, reads.ram, reads.files, reads.megabytes, reads.prompt, reads.offloaded) ||
            reads.prompt > done.prompt) return false;
        width = 15;
        if (!fields.empty() && fields.front() >= '0' && fields.front() <= '9') {
            Count accepted, offered, suffix, total, windows;
            if (!read(fields, accepted, offered, suffix, total, windows) || accepted > offered || suffix > total) return false;
            width = 20;
        }
        while (!fields.empty() && family == Dialect::program) {
            Text pair = take(fields);
            const Text key = take(pair, '=');
            if (key == "chunk") {
                if (!once(pair, done.chunk)) return false;
            } else if (key == "experts_streamed") {
                if (!once(pair, done.experts_streamed)) return false;
            } else return false;
        }
    }
    const auto& widths = layout(family).widths;
    return fields.empty() && std::ranges::find(widths, width) != widths.end() &&
           (width != 5 || (done.finish == "cancel" && done.generated == 0));
}

bool batch_tail(Text fields, Dialect family, Done& done) {
    if (family == Dialect::split) {
        auto& drafts = done.drafts.emplace();
        Count rounds;
        return read(fields, drafts.accepted, drafts.offered, rounds) && fields.empty() && drafts.accepted <= drafts.offered;
    }
    bool has_read = false;
    while (!fields.empty()) {
        Text pair = take(fields);
        const Text key = take(pair, '=');
        if (key == "read" && !has_read) {
            if (!number(pair, done.prompt_ms)) return false;
            has_read = true;
        } else if (key == "drafts" && !done.drafts) {
            auto& drafts = done.drafts.emplace();
            if (!number(take(pair, ':'), drafts.offered) || !number(pair, drafts.accepted) ||
                drafts.accepted > drafts.offered) return false;
        } else return false;
    }
    return true;
}
}

std::optional<Dialect> dialect(Text name) {
    for (const auto& item : layouts) if (name == item.name) return item.family;
    return std::nullopt;
}

Failure Frames::fail(Text code) {
    phase_ = Phase::failed;
    failure_ = Failure{code};
    return failure_;
}

Event Frames::next(Text& bytes) {
    if (phase_ == Phase::failed) return failure_;
    if (phase_ == Phase::closed) return fail("closed");
    const auto room = max_line - used_;
    const auto end = bytes.substr(0, room + 1).find('\n');
    if (end == Text::npos && bytes.size() > room) return fail("oversized");
    Text line = bytes.substr(0, end);
    if (used_ || end == Text::npos) {
        std::copy(line.begin(), line.end(), buffer_.begin() + used_);
        used_ += line.size();
        if (end == Text::npos) {
            bytes = {};
            return NeedMore{};
        }
        line = Text(buffer_.data(), used_);
        used_ = 0;
    }
    bytes.remove_prefix(end + 1);
    if (line.ends_with('\r')) line.remove_suffix(1);
    if (line.empty() || line.back() == ' ' || std::ranges::any_of(line, [](unsigned char ch) { return ch < 32 || ch == 127; }))
        return fail("malformed");
    return parse(line);
}

std::optional<Failure> Frames::finish() {
    if (phase_ == Phase::failed) return failure_;
    const auto busy = [](const auto& entry) { return entry.has_value(); };
    if (used_ || phase_ == Phase::starting || control_ || std::ranges::any_of(slots_, busy) ||
        std::ranges::any_of(requests_, busy)) return fail("truncated");
    phase_ = Phase::closed;
    return std::nullopt;
}

Frames::Turn* Frames::request(Count id) {
    for (auto& turn : requests_) if (turn && std::get<Request>(turn->route).id == id) return &*turn;
    return nullptr;
}

Event Frames::generate(Text fields, bool batch) {
    Generate gen;
    if (batch) {
        unsigned slot;
        if (!layout(family_).batch || !read(fields, slot) || slot >= slots_.size() || slots_[slot]) return fail("slot");
        gen.route = Slot{slot};
    }
    if (control_ || !read(fields, gen.limit)) return fail("generation");
    std::optional<Count> rid;
    while (fields.find(' ') != Text::npos) {
        Text value = take(fields);
        const Text key = take(value, '=');
        if (key.empty() || value.empty()) return fail("option");
        if (key == "rid" && !once(value, rid)) return fail("request");
        if (key == "seed" && !once(value, gen.seed)) return fail("option");
        if (key == "top_k" && !once(value, gen.top_k)) return fail("option");
        if (key == "hold") {
            unsigned budget;
            int id;
            if (!(batch ? ready_.hold_batch : ready_.hold) || !number(take(value, ':'), budget) || !budget || !number(value, id))
                return fail("option");
        }
    }
    gen.ids = fields;
    if (!token_list(fields, gen.prompt) || gen.prompt > ready_.context || gen.limit > ready_.context - gen.prompt)
        return fail("prompt");
    if (ready_.multi) {
        if (!rid || !*rid || request(*rid)) return fail("request");
        gen.route = Request{*rid};
        for (unsigned i = 0; i < ready_.multi; ++i) {
            if (requests_[i]) continue;
            requests_[i] = Turn{gen.limit, gen.prompt, 0, gen.route};
            return gen;
        }
        return fail("capacity");
    }
    if (rid) return fail("request");
    control_ = Turn{gen.limit, gen.prompt, 0, gen.route};
    return gen;
}

Event Frames::complete(Turn& turn, Text fields, bool batch_end) {
    Done done;
    done.route = turn.route;
    done.prompt = turn.prompt;
    if (!read(fields, done.generated)) return fail("done");
    if (!batch_end && !read(fields, done.prompt, done.prompt_ms, done.decode_ms)) return fail("done");
    if (done.generated != turn.emitted || done.prompt != turn.prompt) return fail("count");
    const bool admitting = !batch_end && std::holds_alternative<Slot>(done.route);
    const Text reason = take(fields);
    if (reason == "nonfinite") return fail("nonfinite");
    if (reason == "stop") done.finish = "stop";
    else if (reason == "length") done.finish = "length";
    else if (reason == "cancel" || (family_ == Dialect::nemochonk && reason == "stopped")) done.finish = "cancel";
    else if (reason == "hold" && (std::holds_alternative<Slot>(done.route) ? ready_.hold_batch : ready_.hold)) done.finish = "hold";
    else if (admitting && (reason == "admit" || reason == "continue")) done.finish = "admit";
    else return fail("reason");
    if (batch_end) {
        if (!read(fields, done.decode_ms) || !batch_tail(fields, family_, done)) return fail("layout");
        slots_[std::get<Slot>(done.route).index].reset();
    } else {
        if (!tail(fields, family_, done)) return fail("layout");
        if (admitting) {
            if (turn.emitted > 1) return fail("count");
            admission_ = done;
            return Admission{std::get<Slot>(done.route), false};
        }
        if (ready_.multi) {
            for (auto& entry : requests_) if (entry && &*entry == &turn) { entry.reset(); break; }
        } else control_.reset();
    }
    return done;
}

Event Frames::parse(Text fields) {
    const Text kind = take(fields);
    if (kind == "ERR") {
        if (fields.starts_with("fatal ") || fields.starts_with("verify:") || fields.starts_with("verify batch:")) return fail("fatal");
        return fail("engine");
    }
    if (kind == "INFO" && sample(kind, fields, family_)) return Telemetry{kind, fields};
    if (phase_ == Phase::starting) {
        if (kind != "READY" || !capabilities(fields, family_, ready_)) return fail("ready");
        phase_ = Phase::ready;
        return ready_;
    }
    if (kind == "GEN" || kind == "BGEN") return generate(fields, kind == "BGEN");
    if (kind == "BSTAT" || kind == "PSTAT" || (ready_.multi && (kind == "STAT" || kind == "NOTE"))) {
        if (!sample(kind, fields, family_)) return fail("telemetry");
        return Telemetry{kind, fields};
    }
    if (kind == "BADM") {
        unsigned index, more;
        if (!admission_ || !read(fields, index, more) || !fields.empty() || more > 1 ||
            index != std::get<Slot>(admission_->route).index) return fail("admission");
        if (more) {
            if (control_->emitted >= control_->limit || (admission_->finish != "admit" && admission_->finish != "length"))
                return fail("admission");
            slots_[index] = *control_;
        } else if (admission_->finish == "admit") return fail("admission");
        const Done done = *admission_;
        admission_.reset();
        control_.reset();
        if (!more) return done;
        return Admission{Slot{index}, true};
    }
    const bool batch = kind == "BT" || kind == "BDONE";
    Turn* turn = nullptr;
    if (batch) {
        unsigned index;
        if (!read(fields, index) || index >= slots_.size() || !slots_[index]) return fail("slot");
        turn = &*slots_[index];
    } else if (ready_.multi) {
        Count id;
        if (!read(fields, id) || !(turn = request(id))) return fail("request");
    } else if (control_ && !admission_) turn = &*control_;
    if (!turn) return fail("sequence");
    if (kind == "T" || kind == "BT") {
        int id;
        if (!read(fields, id) || !fields.empty()) return fail("token");
        if (turn->emitted >= turn->limit) return fail("count");
        ++turn->emitted;
        return Token{turn->route, id};
    }
    if (kind == "DONE" || kind == "BDONE") return complete(*turn, fields, batch);
    if (kind == "PP" || kind == "RESUME" || kind == "STAT") {
        if (!sample(kind, fields, family_)) return fail("telemetry");
        return Telemetry{kind, fields};
    }
    return fail("unknown");
}
}

#else

#include <iostream>

namespace {
using namespace cata::worker;
using Text = std::string_view;
constexpr Text example = "READY 64 stop hold holdb\nGEN 3 seed=17 top_k=8 5,6\nPP 2 2 1.0 2000.0\n"
                         "T 42\nT 7\nT 42\nDONE 3 2 1.0 2.5 length 0 0 0\n";

struct Replay {
    Frames frames;
    bool measuring;
    std::uint64_t tokens = 0, samples = 0, completions = 0;
    std::array<int, 3> observed{};

    bool feed(Text bytes) {
        while (!bytes.empty()) {
            auto event = frames.next(bytes);
            if (auto* error = std::get_if<Failure>(&event)) {
                Text retry = "READY 64 stop\n";
                const auto again = frames.next(retry);
                const auto ended = frames.finish();
                if (!std::holds_alternative<Failure>(again) || !ended || ended->code != error->code) {
                    std::cerr << "failure-not-sticky\n";
                    return false;
                }
                std::cerr << error->code << '\n';
                return false;
            }
            if (auto* token = std::get_if<Token>(&event)) {
                if (tokens < observed.size()) observed[tokens] = token->id;
                ++tokens;
                if (!measuring) {
                    if (auto* slot = std::get_if<Slot>(&token->route)) std::cout << "slot=" << slot->index << ' ';
                    if (auto* request = std::get_if<Request>(&token->route)) std::cout << "rid=" << request->id << ' ';
                    std::cout << "T " << token->id << '\n';
                }
            }
            if (std::holds_alternative<Telemetry>(event)) ++samples;
            if (std::holds_alternative<Done>(event)) ++completions;
        }
        return true;
    }

    int finish() {
        if (auto error = frames.finish()) {
            std::cerr << error->code << '\n';
            return 1;
        }
        if (!completions) {
            std::cerr << "no-completion\n";
            return 1;
        }
        if (measuring) {
            if (completions != 1 || samples != 1 || tokens != 3 || observed != std::array{42, 7, 42}) return 1;
            std::cout << "done " << tokens << " 0 " << observed[0] << '.' << observed[1] << '.' << observed[2] << '\n';
        } else std::cout << "ok tokens=" << tokens << " telemetry=" << samples << " completed=" << completions << '\n';
        std::cout.flush();
        return std::cout ? 0 : 1;
    }
};
}

int main(int argc, char** argv) {
    const Text mode = argc > 1 ? argv[1] : "";
    if (argc == 2 && (mode == "--measure" || mode == "--example")) {
        Replay replay{Frames{Dialect::inkling}, mode == "--measure"};
        if (replay.measuring) {
            std::cout << "ready\n" << std::flush;
            char go[3];
            if (!std::cin.read(go, 3) || Text(go, 3) != "go\n") return 1;
        }
        return replay.feed(example) ? replay.finish() : 1;
    }
    auto family = dialect(mode);
    if (!family || (argc != 2 && !(argc == 3 && Text(argv[2]) == "--bytewise"))) {
        std::cerr << "usage: cata-frames DIALECT [--bytewise] | --example | --measure\n";
        return 2;
    }
    Replay replay{Frames{*family}, false};
    char chunk[4096];
    while (std::cin.read(chunk, argc == 3 ? 1 : sizeof chunk) || std::cin.gcount()) {
        if (!replay.feed(Text(chunk, static_cast<std::size_t>(std::cin.gcount())))) return 1;
    }
    return std::cin.eof() && !std::cin.bad() ? replay.finish() : 1;
}
#endif
