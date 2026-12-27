#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace cata {

enum class TokenId : std::uint32_t {};
enum class MergeRank : std::uint32_t {};
enum class TokenType : std::uint8_t {
    unspecified, normal, unknown, control, user_defined, unused, byte
};

struct Token {
    std::string_view symbol;
    TokenType type;
};

struct TokenizerProfile {
    std::string pre;
    std::string split_rule;
    bool ignore_merges;
    bool nfc;
};

class VocabularyError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

std::string_view byte_symbol(std::uint8_t byte);
std::optional<std::uint8_t> symbol_byte(std::string_view symbol);

class Vocabulary {
public:
    static Vocabulary load(const std::filesystem::path& pack);
    Vocabulary(Vocabulary&&) = default;
    Vocabulary& operator=(Vocabulary&&) = default;

    const TokenizerProfile& profile() const { return profile_; }
    const auto& special_ids() const { return special_ids_; }
    std::size_t size() const { return tokens_.size(); }
    std::size_t merge_count() const { return ranks_.size(); }
    std::optional<TokenId> id(std::string_view symbol) const;
    Token token(TokenId id) const;
    std::string token_bytes(TokenId id) const;
    std::optional<MergeRank> rank(TokenId left, TokenId right) const;

private:
    Vocabulary() = default;
    struct SymbolHash {
        using is_transparent = void;
        std::size_t operator()(std::string_view text) const noexcept {
            return std::hash<std::string_view>{}(text);
        }
    };
    TokenizerProfile profile_{};
    std::map<std::string, TokenId, std::less<>> special_ids_;
    std::unordered_map<std::string, TokenId, SymbolHash, std::equal_to<>> ids_;
    std::vector<Token> tokens_;
    std::unordered_map<std::uint64_t, MergeRank> ranks_;
};

}
