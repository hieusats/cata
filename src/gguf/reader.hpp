#pragma once

#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>

namespace cata::gguf {

struct Metadata {
    std::optional<std::string> architecture;
    std::optional<std::string> projector_type;
    std::optional<std::string> tokenizer_model;
    bool tokens_present = false;
    bool merges_present = false;
    std::uint64_t header_bytes = 0;
};

struct Rejection : std::runtime_error {
    using std::runtime_error::runtime_error;
};

Metadata inspect(const char* path);

}
