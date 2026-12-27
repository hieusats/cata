#include <cata/vocabulary.hpp>

#include <array>
#include <charconv>
#include <fstream>
#include <set>
#include <utility>

namespace cata {
namespace {

constexpr std::size_t max_items = 2'000'000;
constexpr std::size_t max_file = 64 * 1024 * 1024;
constexpr std::size_t max_string = 1024 * 1024;

std::string read_file(const std::filesystem::path& dir, const char* name) {
    auto path = dir / name;
    std::error_code ec;
    if (!std::filesystem::is_regular_file(path, ec))
        throw VocabularyError(std::string("expected regular file: ") + name);
    auto size = std::filesystem::file_size(path, ec);
    if (ec || size > max_file) throw VocabularyError(std::string("invalid file size: ") + name);
    std::ifstream input(path, std::ios::binary);
    std::string data(size, '\0');
    if (!input.read(data.data(), data.size()) || input.peek() != std::char_traits<char>::eof() || input.bad())
        throw VocabularyError(std::string("cannot read complete file: ") + name);
    return data;
}

void append_utf8(std::string& out, unsigned cp) {
    if (cp < 0x80) {
        out.push_back(static_cast<char>(cp));
        return;
    }
    if (cp < 0x800) {
        out.push_back(static_cast<char>(0xc0 | (cp >> 6)));
    } else {
        if (cp < 0x10000) {
            out.push_back(static_cast<char>(0xe0 | (cp >> 12)));
        } else {
            out.push_back(static_cast<char>(0xf0 | (cp >> 18)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 63)));
        }
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 63)));
    }
    out.push_back(static_cast<char>(0x80 | (cp & 63)));
}

class Json {
public:
    Json(const std::filesystem::path& dir, const char* file)
        : name(file), data(read_file(dir, file)), rest(data) {}

    bool take(char c) {
        space();
        if (!rest.starts_with(c)) return false;
        rest.remove_prefix(1);
        return true;
    }

    void expect(char c) {
        if (!take(c)) invalid();
    }

    void finish() {
        space();
        if (!rest.empty()) invalid();
    }

    bool is_null() {
        space();
        if (!rest.starts_with("null")) return false;
        rest.remove_prefix(4);
        return true;
    }

    std::uint32_t number() {
        space();
        std::uint32_t value;
        auto first = rest.data();
        auto [end, error] = std::from_chars(first, first + rest.size(), value);
        if (error != std::errc{} || (end - first > 1 && *first == '0')) invalid();
        rest.remove_prefix(end - first);
        return value;
    }

    std::string string() {
        expect('"');
        std::string text;
        for (;;) {
            auto c = next();
            if (text.size() > max_string || c < 0x20) invalid();
            if (c == '"') return text;
            if (c == '\\') {
                auto escape = next();
                if (escape == 'u') {
                    unsigned cp = hex4();
                    if (cp >= 0xd800 && cp <= 0xdbff) {
                        if (next() != '\\' || next() != 'u') invalid();
                        unsigned low = hex4();
                        if (low < 0xdc00 || low > 0xdfff) invalid();
                        cp = 0x10000 + ((cp - 0xd800) << 10) + low - 0xdc00;
                    } else if (cp >= 0xdc00 && cp <= 0xdfff) invalid();
                    append_utf8(text, cp);
                } else {
                    auto i = std::string_view("\"\\/bfnrt").find(static_cast<char>(escape));
                    if (i == std::string_view::npos) invalid();
                    text.push_back("\"\\/\b\f\n\r\t"[i]);
                }
            } else {
                text.push_back(static_cast<char>(c));
                if (c < 0x80) continue;
                if (c < 0xc2 || c > 0xf4) invalid();
                int count = c < 0xe0 ? 1 : c < 0xf0 ? 2 : 3;
                for (int i = 0; i < count; ++i) {
                    auto b = next();
                    if (b < 0x80 || b > 0xbf) invalid();
                    if (i == 0 && ((c == 0xe0 && b < 0xa0) || (c == 0xed && b > 0x9f) ||
                                   (c == 0xf0 && b < 0x90) || (c == 0xf4 && b > 0x8f))) invalid();
                    text.push_back(static_cast<char>(b));
                }
            }
        }
    }

    template<class ReadMember>
    void object(ReadMember read_member) {
        expect('{');
        if (take('}')) return;
        do {
            auto key = string();
            expect(':');
            read_member(std::move(key));
        } while (take(','));
        expect('}');
    }

    void skip_metadata(unsigned depth = 0) {
        if (depth > 32) invalid();
        space();
        if (rest.starts_with('"')) {
            string();
        } else if (rest.starts_with('{')) {
            std::set<std::string> keys;
            object([&](std::string key) {
                if (keys.size() >= 4096 || !keys.insert(std::move(key)).second) invalid();
                skip_metadata(depth + 1);
            });
        } else if (take('[')) {
            if (take(']')) return;
            do { skip_metadata(depth + 1); } while (take(','));
            expect(']');
        } else if (rest.starts_with("true")) {
            rest.remove_prefix(4);
        } else if (rest.starts_with("false")) {
            rest.remove_prefix(5);
        } else if (!is_null()) {
            number();
        }
    }

private:
    const char* name;
    std::string data;
    std::string_view rest;

    [[noreturn]] void invalid() const {
        throw VocabularyError(std::string("invalid JSON value in ") + name);
    }
    void space() {
        while (!rest.empty() && (rest.front() == ' ' || rest.front() == '\n' ||
               rest.front() == '\r' || rest.front() == '\t')) rest.remove_prefix(1);
    }
    unsigned char next() {
        if (rest.empty()) invalid();
        auto c = static_cast<unsigned char>(rest.front());
        rest.remove_prefix(1);
        return c;
    }
    unsigned hex4() {
        unsigned value = 0;
        for (int i = 0; i < 4; ++i) {
            auto c = next();
            value *= 16;
            if (c >= '0' && c <= '9') value += c - '0';
            else if (c >= 'a' && c <= 'f') value += c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') value += c - 'A' + 10;
            else invalid();
        }
        return value;
    }
};

TokenizerProfile profile_for(std::string pre, const std::string& normalizer) {
    if (pre.empty()) pre = "qwen35";
    if (!normalizer.empty() && normalizer != "nfc") throw VocabularyError("unknown normalizer");
    bool o200k = pre == "o200k" || pre == "o200k_base" || pre == "gpt-4o" || pre == "inkling" || pre == "inkling2";
    std::string rule;
    if (pre == "qwen4" || pre == "qwen35") rule = "qwen35";
    else if (pre == "qwen2" || pre == "ling32" || pre == "nemochonk") rule = pre;
    else if (pre.starts_with("deepseek") || pre == "hy_v4" || pre == "joyai-llm") rule = "deepseek3";
    else if (o200k || pre == "llama4") rule = "o200k";
    else throw VocabularyError("unknown pre-tokenizer");
    return {pre, rule, o200k || pre == "qwen4", normalizer == "nfc"};
}

std::uint64_t pair_key(TokenId left, TokenId right) {
    return (static_cast<std::uint64_t>(left) << 32) | static_cast<std::uint32_t>(right);
}

struct Alphabet {
    std::array<std::string, 256> symbols;
    std::unordered_map<std::string_view, std::uint8_t> bytes;

    Alphabet() {
        unsigned replacement = 256;
        for (unsigned b = 0; b < symbols.size(); ++b) {
            bool visible = (b >= 33 && b <= 126) || (b >= 161 && b <= 172) || b >= 174;
            append_utf8(symbols[b], visible ? b : replacement++);
            bytes.emplace(symbols[b], static_cast<std::uint8_t>(b));
        }
    }
};

const Alphabet& alphabet() {
    static const Alphabet value;
    return value;
}

}

std::string_view byte_symbol(std::uint8_t byte) {
    return alphabet().symbols[byte];
}

std::optional<std::uint8_t> symbol_byte(std::string_view symbol) {
    const auto& bytes = alphabet().bytes;
    auto it = bytes.find(symbol);
    if (it == bytes.end()) return std::nullopt;
    return it->second;
}

Vocabulary Vocabulary::load(const std::filesystem::path& pack) {
    std::error_code ec;
    auto dir = std::filesystem::is_directory(pack / "tokenizer", ec) ? pack / "tokenizer" : pack;
    Vocabulary result;
    std::optional<std::uint32_t> size, merges;
    {
        Json config(dir, "tokenizer.json");
        std::string pre, normalizer;
        std::set<std::string> keys;
        config.object([&](const std::string& key) {
            if (keys.size() >= 4096 || !keys.insert(key).second) throw VocabularyError("invalid config keys");
            if (key == "pre") {
                if (!config.is_null()) pre = config.string();
            } else if (key == "normalizer") {
                if (!config.is_null()) normalizer = config.string();
            } else if (key == "model") {
                if (config.string() != "gpt2") throw VocabularyError("expected gpt2 model");
            } else if (key == "vocab_size") size = config.number();
            else if (key == "n_merges") merges = config.number();
            else if (key == "special_ids") {
                if (!config.is_null()) config.object([&](std::string name) {
                    if (name.empty() || result.special_ids_.size() >= 4096 ||
                        !result.special_ids_.emplace(std::move(name), TokenId{config.number()}).second)
                        throw VocabularyError("invalid special ID keys");
                });
            } else config.skip_metadata();
        });
        config.finish();
        result.profile_ = profile_for(std::move(pre), normalizer);
    }
    if (size > max_items || merges > max_items) throw VocabularyError("pack exceeds item limit");
    {
        Json vocab(dir, "vocab.json");
        vocab.object([&](std::string symbol) {
            auto id = TokenId{vocab.number()};
            if (symbol.empty() || result.ids_.size() >= max_items) throw VocabularyError("invalid vocabulary entry");
            if (!result.ids_.emplace(std::move(symbol), id).second) throw VocabularyError("duplicate token symbol");
        });
        vocab.finish();
    }
    if (result.ids_.empty() || (size && *size != result.ids_.size())) throw VocabularyError("vocabulary size mismatch");
    result.tokens_.resize(result.ids_.size());
    for (const auto& [symbol, id] : result.ids_) {
        auto index = static_cast<std::size_t>(id);
        if (index >= result.size()) throw VocabularyError("token ID outside vocabulary");
        if (!result.tokens_[index].symbol.empty()) throw VocabularyError("duplicate token ID");
        result.tokens_[index] = {symbol, TokenType::unspecified};
    }
    for (const auto& entry : result.special_ids_) {
        if (static_cast<std::size_t>(entry.second) >= result.size()) throw VocabularyError("special ID outside vocabulary");
    }
    if (result.profile_.pre == "hy_v4") {
        for (std::string name : {"bos", "eos", "padding"}) {
            auto it = result.special_ids_.find("tokenizer.ggml." + name + "_token_id");
            if (it != result.special_ids_.end()) result.special_ids_.try_emplace(name, it->second);
        }
    }
    {
        Json types(dir, "token_type.json");
        if (!types.is_null()) {
            types.expect('[');
            std::size_t i = 0;
            if (!types.take(']')) {
                do {
                    auto type = types.number();
                    if (type > 6) throw VocabularyError("invalid token type");
                    if (i == result.size()) throw VocabularyError("token type count mismatch");
                    result.tokens_[i++].type = static_cast<TokenType>(type);
                } while (types.take(','));
                types.expect(']');
            }
            if (i != result.size()) throw VocabularyError("token type count mismatch");
        }
        types.finish();
    }
    auto data = read_file(dir, "merges.txt");
    std::string_view lines(data);
    while (!lines.empty()) {
        auto end = lines.find_first_of("\r\n");
        auto line = lines.substr(0, end);
        lines.remove_prefix(line.size() + (end != std::string_view::npos));
        if (line.empty()) continue;
        auto sep = line.find(' ');
        if (sep == std::string_view::npos || sep == 0 || sep + 1 == line.size() ||
            line.find(' ', sep + 1) != std::string_view::npos) throw VocabularyError("expected two merge operands");
        auto left = result.id(line.substr(0, sep));
        auto right = result.id(line.substr(sep + 1));
        if (!left || !right) throw VocabularyError("merge operand outside vocabulary");
        if (result.merge_count() == max_items) throw VocabularyError("pack exceeds item limit");
        auto rank = static_cast<MergeRank>(result.merge_count());
        if (!result.ranks_.emplace(pair_key(*left, *right), rank).second) throw VocabularyError("duplicate merge pair");
    }
    if (merges && *merges != result.merge_count()) throw VocabularyError("merge count mismatch");
    return result;
}

std::optional<TokenId> Vocabulary::id(std::string_view symbol) const {
    auto it = ids_.find(symbol);
    if (it == ids_.end()) return std::nullopt;
    return it->second;
}

Token Vocabulary::token(TokenId id) const {
    return tokens_.at(static_cast<std::size_t>(id));
}

std::optional<MergeRank> Vocabulary::rank(TokenId left, TokenId right) const {
    auto it = ranks_.find(pair_key(left, right));
    if (it == ranks_.end()) return std::nullopt;
    return it->second;
}

std::string Vocabulary::token_bytes(TokenId id) const {
    auto [text, type] = token(id);
    if (type == TokenType::control || type == TokenType::user_defined) return std::string(text);
    std::string raw;
    raw.reserve(text.size());
    while (!text.empty()) {
        auto symbol = text.substr(0, static_cast<unsigned char>(text.front()) < 128 ? 1 : 2);
        auto byte = symbol_byte(symbol);
        if (!byte) throw VocabularyError("token outside byte alphabet");
        raw.push_back(static_cast<char>(*byte));
        text.remove_prefix(symbol.size());
    }
    return raw;
}

}
