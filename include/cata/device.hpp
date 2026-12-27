#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace cata::device {

enum class Backend { cpu, cuda, hip, sycl, metal };
enum class Status { available, no_visible_devices, missing_runtime, unsupported_platform, error };

struct Device {
    unsigned ordinal;
    std::optional<std::string> architecture;
    std::optional<std::uint64_t> total_bytes;
    std::optional<std::uint64_t> free_bytes;
    std::optional<bool> shared_memory;
    std::optional<bool> available;
};

struct Probe {
    Backend backend;
    Status status;
    std::string diagnostic;
    std::vector<Device> devices;
};

[[nodiscard]] std::vector<Probe> inspect();

}
