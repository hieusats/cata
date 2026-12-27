add_library(cata_vocabulary STATIC src/text/vocabulary.cpp include/cata/vocabulary.hpp)
target_include_directories(cata_vocabulary PUBLIC "${PROJECT_SOURCE_DIR}/include")
target_compile_features(cata_vocabulary PUBLIC cxx_std_20)

set(probe "${CMAKE_CURRENT_BINARY_DIR}/C010.cpp")
file(GENERATE OUTPUT "${probe}" CONTENT [=[
#include <cata/vocabulary.hpp>

#include <iostream>
#include <sstream>

namespace {
using namespace cata;

void check_ids(const Vocabulary& vocab) {
    for (std::size_t i = 0; i < vocab.size(); ++i) {
        auto id = static_cast<TokenId>(i);
        if (vocab.id(vocab.token(id).symbol) != id) throw VocabularyError("token ID mismatch");
    }
    for (unsigned b = 0; b < 256; ++b) {
        if (symbol_byte(byte_symbol(static_cast<std::uint8_t>(b))) != b)
            throw VocabularyError("byte symbol mismatch");
    }
}

std::string inspect(const Vocabulary& vocab, int count, char** symbols) {
    const auto& profile = vocab.profile();
    std::ostringstream out;
    out << std::boolalpha << "{\"split_rule\":\"" << profile.split_rule
        << "\",\"ignore_merges\":" << profile.ignore_merges << ",\"nfc\":" << profile.nfc
        << ",\"ids_checked\":" << vocab.size() << ",\"merges\":" << vocab.merge_count()
        << ",\"special_ids\":" << vocab.special_ids().size() << ",\"bytes_checked\":256,\"tokens\":[";
    std::optional<TokenId> previous;
    for (int i = 0; i < count; ++i) {
        if (i) out << ',';
        auto id = vocab.id(symbols[i]);
        if (!id) {
            out << "null";
        } else {
            out << "{\"id\":" << static_cast<unsigned>(*id)
                << ",\"type\":" << static_cast<unsigned>(vocab.token(*id).type) << ",\"hex\":\"";
            constexpr char digits[] = "0123456789abcdef";
            for (unsigned char byte : vocab.token_bytes(*id)) out << digits[byte >> 4] << digits[byte & 15];
            out << "\",\"rank\":";
            auto rank = previous ? vocab.rank(*previous, *id) : std::nullopt;
            if (rank) out << static_cast<unsigned>(*rank);
            else out << "null";
            out << '}';
        }
        previous = id;
        if (out.tellp() > 1'000'000) throw VocabularyError("probe output too large");
    }
    out << "]}";
    return out.str();
}

std::string special(const Vocabulary& vocab, std::string_view name) {
    auto found = vocab.special_ids().find(name);
    if (found == vocab.special_ids().end()) return "{\"id\":null}";
    return "{\"id\":" + std::to_string(static_cast<unsigned>(found->second)) + "}";
}
}

int main(int argc, char** argv) {
    bool measure = argc == 3 && std::string_view(argv[1]) == "--measure";
    bool protocol = argc >= 5 && std::string_view(argv[1]) == "--strata-protocol" && std::string_view(argv[2]) == "1";
    bool lookup = protocol && argc == 6 && std::string_view(argv[3]) == "special";
    if (!measure && !lookup && !(protocol && std::string_view(argv[3]) == "inspect")) {
        std::cerr << "usage: cata-vocabulary --strata-protocol 1 inspect PACK [SYMBOL ...]\n"
                     "       cata-vocabulary --strata-protocol 1 special PACK NAME\n"
                     "       cata-vocabulary --measure PACK\n";
        return 2;
    }
    if (measure) {
        std::cout << "ready" << std::endl;
        std::string request;
        if (!std::getline(std::cin, request) || std::cin.eof() || request != "go") return 2;
    }
    try {
        auto vocab = cata::Vocabulary::load(argv[measure ? 2 : 4]);
        check_ids(vocab);
        if (measure) {
            std::cout << "done " << vocab.size() << " 0 ids." << vocab.size() << '.' << vocab.merge_count() << std::endl;
        } else {
            auto result = lookup ? special(vocab, argv[5]) : inspect(vocab, argc - 5, argv + 5);
            std::cout << "{\"protocol\":1,\"ok\":true,\"result\":" << result << "}\n";
        }
    } catch (const cata::VocabularyError& error) {
        if (measure) return 1;
        std::cout << "{\"protocol\":1,\"ok\":false,\"error\":{\"code\":5,\"message\":\"" << error.what() << "\"}}\n";
    }
    return std::cout.flush() ? 0 : 1;
}
]=])

add_executable(C010 "${probe}")
target_link_libraries(C010 PRIVATE cata_vocabulary)
set_target_properties(C010 PROPERTIES OUTPUT_NAME cata-vocabulary)
cata_module(C010 DEPENDS C004 TEST "${CMAKE_COMMAND}" "-DC010_PROBE=$<TARGET_FILE:C010>"
    -P "${PROJECT_SOURCE_DIR}/tests/C010.cmake")
