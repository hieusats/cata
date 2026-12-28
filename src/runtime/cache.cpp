#include "cata/cache.hpp"

#include <algorithm>
#include <utility>

#ifndef CATA_CACHE_PROBE

namespace cata::cache {
using namespace std::chrono_literals;
using worker::Failure;

struct Generation {};
struct Request {
    unsigned limit;
    std::size_t reuse;
};

PrefixCache::PrefixCache(std::size_t capacity) : capacity_(capacity), epoch_(std::make_shared<Generation>()) {}

std::size_t PrefixCache::Resident::match(const Tokens& prompt) const {
    const auto fits = [&](std::size_t length) {
        return length < prompt.size() && std::equal(prefix.begin(), prefix.begin() + length, prompt.begin());
    };
    if (fits(prefix.size())) return prefix.size();
    return fits(checkpoint) ? checkpoint : 0;
}

std::variant<Ticket, Failure> PrefixCache::begin(const Epoch& epoch, const Scope& scope,
                                                Tokens prompt, unsigned limit) {
    if (epoch != epoch_) return Failure{"stale"};
    if (scope.model.empty() || scope.user.empty() || scope.session.empty() || scope.argv.empty() ||
        !limit || prompt.empty() || prompt.size() > scope.context || limit > scope.context - prompt.size() ||
        std::ranges::any_of(prompt, [&](unsigned id) { return id >= scope.vocabulary; }))
        return Failure{"arguments"};

    auto selected = residents_.end();
    auto oldest = residents_.end();
    std::size_t reuse = 0;
    for (auto it = residents_.begin(); it != residents_.end(); ++it) {
        if (it->active) continue;
        oldest = it;
        if (it->scope != scope) continue;
        if (const auto n = it->match(prompt); n > reuse) {
            selected = it;
            reuse = n;
        }
    }
    if (!reuse) {
        if (residents_.size() == capacity_) {
            if (oldest == residents_.end()) return Failure{"capacity"};
            const auto error = oldest->host.close(oldest->host.epoch(), 10s);
            residents_.erase(oldest);
            if (error) return *error;
        }
        selected = residents_.emplace(residents_.end());
        selected->scope = scope;
        const auto start = selected->host.start(worker::Dialect::inkling, scope.argv, 30s);
        if (const auto* error = std::get_if<Failure>(&start)) {
            residents_.erase(selected);
            return *error;
        }
        const auto ready = std::get<worker::Started>(start).capabilities;
        if (ready.context != scope.context || !ready.stop || !ready.hold || !ready.hold_batch) {
            residents_.erase(selected);
            return Failure{"capabilities"};
        }
    }

    std::string command = "GEN " + std::to_string(limit) + " temperature=0 top_k=1 seed=12345 ";
    if (selected->checkpoint) command += "ckpt=0 ";
    else if (prompt.size() >= 16) selected->checkpoint = prompt.size() - 1;
    for (auto id : prompt) command += std::to_string(id) + ',';
    command.back() = '\n';
    auto& host = selected->host;
    if (auto error = host.begin(host.epoch(), command, 30s)) {
        residents_.erase(selected);
        return *error;
    }
    selected->prefix = std::move(prompt);
    selected->active = std::make_shared<Request>(limit, reuse);
    return selected->active;
}

std::variant<Answer, Failure> PrefixCache::finish(const Ticket& ticket) {
    auto it = std::ranges::find(residents_, ticket, &Resident::active);
    if (!ticket || it == residents_.end()) return Failure{"stale"};
    auto reject = [&](Failure failure) {
        residents_.erase(it);
        return failure;
    };
    Tokens ids;
    for (;;) {
        const auto event = it->host.next(it->host.epoch());
        if (!event) return reject({"missing"});
        if (const auto* error = std::get_if<Failure>(&*event)) return reject(*error);
        if (const auto* token = std::get_if<worker::Token>(&*event)) {
            if (unsigned(token->id) >= it->scope.vocabulary) return reject({"token"});
            ids.push_back(unsigned(token->id));
            continue;
        }
        const auto& done = std::get<worker::Done>(*event);
        if (ids.empty() || (done.finish != "stop" && (done.finish != "length" || ids.size() != ticket->limit)) ||
            !done.drafts || done.drafts->offered || done.reused != ticket->reuse)
            return reject({"completion"});
        it->prefix.insert(it->prefix.end(), ids.begin(), ids.end() - 1);
        it->active.reset();
        residents_.splice(residents_.begin(), residents_, it);
        return Answer{std::move(ids), std::string(done.finish), *done.reused};
    }
}

std::optional<Failure> PrefixCache::rotate(const Epoch& epoch) {
    if (epoch != epoch_) return Failure{"stale"};
    for (const auto& entry : residents_) if (entry.active) return Failure{"busy"};
    epoch_ = std::make_shared<Generation>();
    std::optional<Failure> failure;
    for (auto& entry : residents_) {
        if (auto error = entry.host.close(entry.host.epoch(), 10s)) failure = error;
    }
    residents_.clear();
    return failure;
}
}

#else

#include <cstdlib>
#include <iostream>
#include <numeric>
#include <stdexcept>

namespace {
using namespace cata::cache;
using cata::worker::Failure;
using Text = std::string_view;
const Tokens first{23, 24, 25, 26};
const Tokens reply{163, 14, 135, 222};

void require(bool valid, Text why) {
    if (!valid) throw std::runtime_error(std::string(why));
}

template<class T>
T checked(std::variant<T, Failure> result) {
    if (const auto* error = std::get_if<Failure>(&result)) throw std::runtime_error(std::string(error->code));
    return std::get<T>(std::move(result));
}

template<class T>
void rejected(const std::variant<T, Failure>& result, Text why) {
    const auto* error = std::get_if<Failure>(&result);
    require(error && error->code == why, why);
}

void close(PrefixCache& cache) {
    if (auto error = cache.rotate(cache.epoch())) throw std::runtime_error(std::string(error->code));
}

Answer generate(PrefixCache& cache, const Scope& scope, const Tokens& prompt, unsigned reused, unsigned limit = 4) {
    auto answer = checked(cache.finish(checked(cache.begin(cache.epoch(), scope, prompt, limit))));
    require(answer.reused == reused, "wrong reuse");
    return answer;
}

Answer cold(const Scope& scope, const Tokens& prompt) {
    PrefixCache cache(1);
    auto answer = generate(cache, scope, prompt, 0);
    close(cache);
    return answer;
}

std::string output(const Answer& answer) {
    std::string result;
    for (auto id : answer.ids) {
        if (!result.empty()) result += '.';
        result += std::to_string(id);
    }
    return result;
}

void agree(const Answer& a, const Answer& b) {
    require(a.ids == b.ids && a.finish == b.finish, "cold and warm differ");
}

Tokens continuation(const Answer& seed) {
    require(seed.ids == reply && seed.finish == "length" && !seed.reused, "seed");
    Tokens prompt = first;
    prompt.insert(prompt.end(), seed.ids.begin(), seed.ids.end());
    prompt.insert(prompt.end(), {27, 28, 29, 30});
    return prompt;
}

void example(const Scope& scope, bool measure) {
    PrefixCache cache(1);
    const auto prompt = continuation(generate(cache, scope, first, 0));
    const auto reference = cold(scope, prompt);
    if (measure) {
        std::cout << "ready\n" << std::flush;
        std::string line;
        require(std::getline(std::cin, line) && !std::cin.eof() && line == "go", "expected go");
    }
    const auto warm = generate(cache, scope, prompt, 7);
    agree(reference, warm);
    if (measure) std::cout << "done " << warm.ids.size() << " 0 " << output(warm) << '\n' << std::flush;
    else std::cout << "cold=" << output(reference) << " warm=" << output(warm)
                   << " reused=" << warm.reused << " finish=" << warm.finish << '\n';
    close(cache);
}

void diverge(const Scope& scope) {
    PrefixCache cache(2);
    Tokens original(32);
    std::iota(original.begin(), original.end(), 23);
    generate(cache, scope, Tokens(original.begin(), original.begin() + 16), 0, 1);
    generate(cache, scope, Tokens(original.begin(), original.begin() + 8), 0, 1);
    const auto full = generate(cache, scope, original, 16);
    require(full.ids == Tokens{3, 7, 198, 126} && full.finish == "length", "original");
    auto changed = original;
    changed[15] = 99;
    const auto branch = generate(cache, scope, changed, 15);
    agree(cold(scope, changed), branch);
    changed[0] = 22;
    const auto miss = generate(cache, scope, changed, 0);
    agree(cold(scope, changed), miss);
    close(cache);
    std::cout << "original=" << output(full) << " middle=" << output(branch) << " reused=" << branch.reused
              << " first_changed=" << miss.reused << '\n';
}

Scope inkling(const std::string& build, unsigned context) {
    return Scope{"mini", "none", "alice", "first", context, 250, {
        build + "/strata-inkling", "--serve", "--native", build + "/mini.strata", "--cpu",
        "--threads", "2", "--parallel", "1", "--kv-dtype", "fp16", "--max-context", std::to_string(context),
        "--draft", "off"
    }};
}

void rotate(const Scope& scope, const std::string& build) {
    PrefixCache cache(2);
    const auto old = cache.epoch();
    auto ticket = checked(cache.begin(old, scope, first, 4));
    const auto prompt = continuation(checked(cache.finish(ticket)));
    auto model = scope;
    model.model = "replacement";
    const auto reference = generate(cache, model, prompt, 0);
    close(cache);
    rejected(cache.begin(old, scope, prompt, 4), "stale");
    rejected(cache.finish(ticket), "stale");
    const auto stale = cache.rotate(old);
    require(stale && stale->code == "stale", "old epoch");
    agree(reference, generate(cache, scope, prompt, 0));
    close(cache);
    auto adapter = scope, user = scope, session = scope, context = scope;
    adapter.adapter = "other";
    user.user = "bob";
    session.session = "second";
    context.context = 128;
    continuation(generate(cache, scope, first, 0));
    rejected(cache.begin(cache.epoch(), context, prompt, 4), "capabilities");
    close(cache);
    context = inkling(build, 128);
    for (const auto* other : {&adapter, &user, &session, &context}) {
        continuation(generate(cache, scope, first, 0));
        agree(reference, generate(cache, *other, prompt, 0));
        agree(reference, generate(cache, scope, prompt, 7));
        close(cache);
    }
    rejected(cache.begin(cache.epoch(), scope, {250}, 4), "arguments");
    rejected(cache.begin(cache.epoch(), scope, Tokens(253, 1), 4), "arguments");
    std::cout << "model=" << reference.reused << " adapter=0 user=0 session=0 context=0 epoch=stale\n";
}

void capacity(const Scope& a) {
    PrefixCache cache(2);
    auto b = a, c = a;
    b.session = "b";
    c.session = "c";
    const auto epoch = cache.epoch();
    const auto active = checked(cache.begin(epoch, a, first, 4));
    const auto other = checked(cache.begin(epoch, b, first, 4));
    rejected(cache.begin(epoch, c, first, 4), "capacity");
    const auto busy = cache.rotate(epoch);
    require(busy && busy->code == "busy", "active rotation");
    const auto prompt = continuation(checked(cache.finish(other)));
    const auto replacement = checked(cache.begin(epoch, c, first, 4));
    rejected(cache.finish(other), "stale");
    continuation(checked(cache.finish(active)));
    continuation(checked(cache.finish(replacement)));
    const auto warm = generate(cache, a, prompt, 7);
    const auto evicted = generate(cache, b, prompt, 0);
    agree(warm, evicted);
    close(cache);
    std::cout << "full=capacity rotation=busy active=" << warm.reused << " evicted=" << evicted.reused
              << " answer=" << output(warm) << '\n';
}
}

int main(int argc, char** argv) {
    if (argc != 3 || argv[1][0] != '/') return 2;
    const std::string build(argv[1]);
    const Text mode(argv[2]);
    const auto scope = inkling(build, 256);
    if (setenv("OMP_NUM_THREADS", "2", 1) || setenv("OMP_DYNAMIC", "FALSE", 1)) return 1;
    try {
        if (mode == "--example" || mode == "--measure") example(scope, mode == "--measure");
        else if (mode == "--diverge") diverge(scope);
        else if (mode == "--rotate") rotate(scope, build);
        else if (mode == "--capacity") capacity(scope);
        else return 2;
        return std::cout.flush() ? 0 : 1;
    } catch (const std::exception& error) {
        std::cerr << "cache failure: " << error.what() << '\n';
        return 1;
    }
}
#endif
