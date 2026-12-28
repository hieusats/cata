#include "reader.hpp"

#include <algorithm>
#include <array>
#include <cerrno>
#include <fcntl.h>
#include <iostream>
#include <string_view>
#include <sys/stat.h>
#include <unistd.h>

namespace cata::gguf {
namespace {

using std::uint32_t;
using std::uint64_t;
constexpr uint64_t header_limit = 64 * 1024 * 1024;
constexpr uint64_t string_limit = 1024 * 1024;
constexpr uint64_t array_limit = 2'000'000;
constexpr uint32_t text = 8, array = 9;
constexpr std::array<unsigned, 13> widths{1, 1, 2, 2, 4, 4, 4, 1, 0, 0, 8, 8, 8};
constexpr auto io_error = "GGUF metadata could not be read";
constexpr auto not_regular = "GGUF shard must be a regular file";

bool valid_utf8(std::string_view input) {
    for (std::size_t i = 0; i < input.size();) {
        const auto first = static_cast<unsigned char>(input[i++]);
        if (first < 0x80) continue;
        if (first < 0xc2 || first > 0xf4) return false;
        const unsigned extra = first < 0xe0 ? 1 : first < 0xf0 ? 2 : 3;
        if (input.size() - i < extra) return false;
        const auto second = static_cast<unsigned char>(input[i]);
        if ((first == 0xe0 && second < 0xa0) || (first == 0xed && second >= 0xa0) ||
            (first == 0xf0 && second < 0x90) || (first == 0xf4 && second >= 0x90)) return false;
        for (unsigned j = 0; j < extra; ++j) {
            if ((input[i++] & 0xc0) != 0x80) return false;
        }
    }
    return true;
}

class Header {
    int fd;
    uint64_t limit;
    uint64_t offset = 0;

    void require(uint64_t bytes) const {
        if (bytes > limit - offset) throw Rejection("GGUF metadata exceeds the bounded inspection limit");
    }

    void read_exact(char* out, std::size_t bytes) {
        require(bytes);
        while (bytes) {
            const auto n = ::pread(fd, out, bytes, static_cast<off_t>(offset));
            if (n < 0 && errno == EINTR) continue;
            if (n < 0) throw Rejection(io_error);
            if (!n) throw Rejection("GGUF metadata is truncated");
            offset += n;
            out += n;
            bytes -= n;
        }
    }

    void skip(uint64_t bytes) {
        require(bytes);
        offset += bytes;
    }

    uint64_t length() {
        const auto n = integer<uint64_t>();
        if (n > string_limit) throw Rejection("GGUF metadata string is too large to inspect");
        require(n);
        return n;
    }

    bool string_array_present() {
        const auto element = integer<uint32_t>();
        const auto count = integer<uint64_t>();
        if (count > array_limit) throw Rejection("GGUF metadata array exceeds the inspection limit");
        if (element == text) {
            require(count * sizeof(uint64_t));
            for (uint64_t i = 0; i < count; ++i) skip(length());
            return count != 0;
        }
        if (element >= widths.size() || !widths[element]) {
            throw Rejection("GGUF metadata has an unsupported array type");
        }
        skip(count * widths[element]);
        return false;
    }

public:
    explicit Header(const char* path) {
        struct stat info{};
        if (::stat(path, &info) != 0) {
            std::string_view name(path);
            while (!name.empty() && name.back() == '/') name.remove_suffix(1);
            const auto slash = name.rfind('/');
            if (slash != std::string_view::npos) name.remove_prefix(slash + 1);
            const bool link = ::lstat(path, &info) == 0 && S_ISLNK(info.st_mode);
            throw Rejection(std::string(name) + (link ? " is a link to a file that is not there" : " is missing"));
        }
        if (!S_ISREG(info.st_mode)) throw Rejection(not_regular);
        fd = ::open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
        if (fd < 0) throw Rejection(io_error);
        const bool ok = ::fstat(fd, &info) == 0 && info.st_size >= 0;
        if (!ok || !S_ISREG(info.st_mode)) {
            ::close(fd);
            throw Rejection(ok ? not_regular : io_error);
        }
        limit = std::min<uint64_t>(info.st_size, header_limit);
    }
    Header(const Header&) = delete;
    Header& operator=(const Header&) = delete;
    ~Header() { ::close(fd); }

    template<class T> T integer() {
        char bytes[sizeof(T)];
        read_exact(bytes, sizeof(bytes));
        T value = 0;
        for (std::size_t i = 0; i < sizeof(T); ++i) {
            value |= T(static_cast<unsigned char>(bytes[i])) << (8 * i);
        }
        return value;
    }

    std::string string() {
        std::string value(length(), '\0');
        read_exact(value.data(), value.size());
        if (!valid_utf8(value)) throw Rejection("GGUF metadata has invalid UTF-8");
        return value;
    }

    Metadata fields(uint64_t count) {
        Metadata result;
        uint64_t alignment = 32;
        for (uint64_t i = 0; i < count; ++i) {
            const auto key = string();
            if (key.size() > 256) throw Rejection("GGUF metadata key is invalid or too long");
            const auto type = integer<uint32_t>();
            auto* field = key == "general.architecture" ? &result.architecture :
                          key == "clip.projector_type" ? &result.projector_type :
                          key == "tokenizer.ggml.model" ? &result.tokenizer_model : nullptr;
            if (field) {
                if (type != text) throw Rejection("GGUF architecture or tokenizer model is not a string");
                *field = string();
                continue;
            }
            if (key == "general.alignment") {
                if (type == 4 || type == 10) {
                    alignment = type == 4 ? integer<uint32_t>() : integer<uint64_t>();
                    continue;
                }
                alignment = 0;
            }
            if (type == array) {
                const bool present = string_array_present();
                if (key == "tokenizer.ggml.tokens") result.tokens_present = present;
                if (key == "tokenizer.ggml.merges") result.merges_present = present;
            } else if (type == text) {
                skip(length());
            } else if (type < widths.size() && widths[type]) {
                skip(widths[type]);
            } else {
                throw Rejection("GGUF metadata has an unsupported value type");
            }
        }
        if (!alignment || alignment > 4096 || (alignment & (alignment - 1))) {
            throw Rejection("GGUF tensor alignment is invalid");
        }
        result.header_bytes = offset;
        return result;
    }
};

}

Metadata inspect(const char* path) {
    Header file(path);
    if (file.integer<uint32_t>() != 0x46554747) throw Rejection("file does not begin with a GGUF header");
    const auto version = file.integer<uint32_t>();
    const auto tensors = file.integer<uint64_t>();
    const auto keys = file.integer<uint64_t>();
    if (version != 3) throw Rejection("Strata metadata preflight requires GGUF v3");
    if (tensors > 100'000 || keys > 4096) {
        throw Rejection("GGUF tensor or metadata count exceeds the inspection limit");
    }
    auto metadata = file.fields(keys);
    if (tensors) throw Rejection("GGUF tensor directories require extent validation");
    return metadata;
}

}

namespace {

void quote(std::string_view value) {
    constexpr char hex[] = "0123456789abcdef";
    std::cout.put('"');
    for (unsigned char c : value) {
        switch (c) {
            case '\n': std::cout << "\\n"; break;
            case '\r': std::cout << "\\r"; break;
            case '\t': std::cout << "\\t"; break;
            case '"': case '\\': std::cout.put('\\').put(c); break;
            default:
                if (c < 32) std::cout << "\\u00" << hex[c >> 4] << hex[c & 15];
                else std::cout.put(c);
        }
    }
    std::cout.put('"');
}

void optional_text(const std::optional<std::string>& value) {
    if (value) quote(*value);
    else std::cout << "null";
}

void report(const cata::gguf::Metadata& result) {
    std::cout << R"({"protocol":1,"ok":true,"result":{"architecture":)";
    optional_text(result.architecture);
    std::cout << R"(,"projector_type":)";
    optional_text(result.projector_type);
    std::cout << R"(,"tokenizer_model":)";
    optional_text(result.tokenizer_model);
    std::cout << std::boolalpha
              << R"(,"tokenizer_tokens_present":)" << result.tokens_present
              << R"(,"tokenizer_merges_present":)" << result.merges_present
              << R"(,"tensor_count_reported":0,"tensor_count_scanned":0,"tensor_types":{},"expert_tensor_types":{})"
              << R"(,"header_bytes_scanned":)" << result.header_bytes
              << R"(,"payload_bytes_required":0,"payload_extent_valid":true}})" << '\n';
}

}

int main(int argc, char** argv) {
    if (argc != 5 || std::string_view(argv[1]) != "--strata-protocol" ||
        std::string_view(argv[2]) != "1" || std::string_view(argv[3]) != "inspect") {
        std::cerr << "usage: strata-gguf-preflight --strata-protocol 1 inspect <shard.gguf>\n";
        return 2;
    }
    try {
        report(cata::gguf::inspect(argv[4]));
    } catch (const cata::gguf::Rejection& error) {
        std::cout << R"({"protocol":1,"ok":false,"error":{"code":5,"message":)";
        quote(error.what());
        std::cout << "}}\n";
    }
    return std::cout.flush() ? 0 : 1;
}
