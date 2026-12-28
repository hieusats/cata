#pragma once

#include "cata/host.hpp"

#include <list>
#include <memory>

namespace cata::cache {

struct Scope {
    std::string model, adapter, user, session;
    unsigned context, vocabulary;
    std::vector<std::string> argv;
    bool operator==(const Scope&) const = default;
};

struct Generation;
struct Request;
using Epoch = std::shared_ptr<const Generation>;
using Ticket = std::shared_ptr<const Request>;
using Tokens = std::vector<unsigned>;
struct Answer {
    Tokens ids;
    std::string finish;
    unsigned reused;
};

class PrefixCache {
public:
    explicit PrefixCache(std::size_t capacity);
    PrefixCache(const PrefixCache&) = delete;
    PrefixCache& operator=(const PrefixCache&) = delete;

    Epoch epoch() const { return epoch_; }
    [[nodiscard]] std::variant<Ticket, worker::Failure> begin(const Epoch& epoch, const Scope& scope,
                                                             Tokens prompt, unsigned limit);
    [[nodiscard]] std::variant<Answer, worker::Failure> finish(const Ticket& ticket);
    [[nodiscard]] std::optional<worker::Failure> rotate(const Epoch& epoch);

private:
    struct Resident {
        Scope scope;
        worker::Host host;
        Tokens prefix;
        std::size_t checkpoint = 0;
        Ticket active;
        std::size_t match(const Tokens& prompt) const;
    };
    std::size_t capacity_;
    Epoch epoch_;
    std::list<Resident> residents_;
};

}
