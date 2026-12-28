#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <variant>

namespace cata::transfer {

struct Request {
    std::filesystem::path job;
    std::string https_url;
    std::uint64_t expected_bytes = 0;
    std::string bearer{};
    std::string trusted_ca_pem{};
};

struct Staged {
    std::filesystem::path partial;
    std::uint64_t bytes;
};

enum class Error { invalid, storage, no_space, occupied, transport, response, wrong_size };

using Result = std::variant<Staged, Error>;

[[nodiscard]] Result stage(const Request& request);

}
