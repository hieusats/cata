#pragma once

#include <filesystem>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

namespace cata::profiles {

enum class Error { invalid = 2, unavailable = 5, conflict = 6, durability = 7 };

struct Failure : std::runtime_error {
    Error code;
    Failure(Error code, const char* message) : std::runtime_error(message), code(code) {}
};

using Setting = std::variant<int, double, bool, std::string>;

struct Profile {
    std::string id;
    std::filesystem::path source_config;
    std::map<std::string, Setting> overrides;
    std::set<std::string> hand_set;
    std::string revision;
};

struct Launch {
    std::string exe;
    std::string tokenizer;
    std::vector<std::string> args;
};

struct Store {
    std::filesystem::path directory;
    Profile import_profile(const std::filesystem::path& input) const;
    Profile load(const std::string& id, const std::string& revision = {}) const;
    Profile set(const std::string& id, const std::string& assignment) const;
};

Launch read_launch(const Profile& profile);

}
