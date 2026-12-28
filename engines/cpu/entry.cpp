#include "cata/host.hpp"

#include <array>
#include <charconv>
#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>

namespace {
using namespace cata::worker;
using namespace std::chrono_literals;
constexpr unsigned vocabulary = 250;
constexpr unsigned context = 256;
using Reply = std::array<unsigned, 4>;

int failure(std::string_view code) {
    std::cerr << "Inkling failure: " << code << '\n';
    return 1;
}
}

int main(int argc, char** argv) {
    const bool measure = argc > 2 && std::string_view(argv[2]) == "--measure";
    const int first = measure ? 3 : 2;
    if (argc <= first || argv[1][0] != '/' || argc - first > int(context - Reply{}.size())) {
        std::cerr << "usage: cata-inkling /absolute/private/build [--measure] ID [ID ...]\n";
        return 2;
    }
    std::string command = "GEN 4 temperature=0 top_k=1 seed=12345 ";
    for (int i = first; i < argc; ++i) {
        const std::string_view field(argv[i]);
        unsigned id;
        const auto end = field.data() + field.size();
        const auto [pos, error] = std::from_chars(field.data(), end, id);
        if (error != std::errc{} || pos != end || id >= vocabulary) {
            std::cerr << "invalid token ID: expected 0 through 249\n";
            return 2;
        }
        if (i != first) command += ',';
        command += std::to_string(id);
    }
    command += '\n';

    const std::string build(argv[1]);
    if (setenv("OMP_NUM_THREADS", "2", 1) || setenv("OMP_DYNAMIC", "FALSE", 1)) return failure("threads");
    Host host;
    const auto start = host.start(Dialect::inkling, {
        build + "/strata-inkling", "--serve", "--native", build + "/mini.strata", "--cpu",
        "--threads", "2", "--parallel", "1", "--kv-dtype", "fp16", "--max-context", "256", "--draft", "off"
    }, 30s);
    if (const auto* error = std::get_if<Failure>(&start)) return failure(error->code);
    const auto [epoch, ready] = std::get<Started>(start);
    if (ready.context != context || !ready.stop || !ready.hold || !ready.hold_batch) return failure("capabilities");
    if (measure) {
        std::cout << "ready\n" << std::flush;
        std::string line;
        if (!std::getline(std::cin, line) || std::cin.eof() || line != "go") return failure("expected go");
    }
    if (auto error = host.begin(epoch, command, 30s)) return failure(error->code);
    Reply ids;
    unsigned count = 0;
    for (;;) {
        const auto event = host.next(epoch);
        if (!event) return failure("missing completion");
        if (const auto* error = std::get_if<Failure>(&*event)) return failure(error->code);
        if (const auto* token = std::get_if<Token>(&*event)) {
            if (count == ids.size() || unsigned(token->id) >= vocabulary) return failure("invalid output ID");
            ids[count++] = unsigned(token->id);
            continue;
        }
        const auto& done = std::get<Done>(*event);
        if (count != ids.size() || done.finish != "length" || done.reused != 0 || !done.drafts || done.drafts->offered)
            return failure("unexpected completion");
        break;
    }
    if (measure) std::cout << "done " << count << " 0 ";
    for (unsigned i = 0; i < count; ++i) {
        if (i) std::cout << (measure ? '.' : ' ');
        std::cout << ids[i];
    }
    std::cout << '\n' << std::flush;
    if (auto error = host.close(epoch, 10s)) return failure(error->code);
    return std::cout ? 0 : 1;
}
