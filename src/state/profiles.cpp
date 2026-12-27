#include "cata/profiles.hpp"

#include <algorithm>
#include <cerrno>
#include <charconv>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <openssl/sha.h>
#include <optional>
#include <string_view>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#include <utility>

#ifdef CATA_PROFILES_PROBE
#include <iostream>
#endif

namespace cata::profiles {
namespace {

namespace fs = std::filesystem;
using std::string;
using std::string_view;
constexpr size_t limit = 1024 * 1024;

void require(bool ok, const char* message = "invalid JSON") {
    if (!ok) throw Failure(Error::invalid, message);
}

void io(bool ok) {
    if (!ok) throw Failure(Error::unavailable, "check file type, size, permissions and storage");
}

struct File {
    int fd;
    explicit File(int fd) : fd(fd) { io(fd >= 0); }
    File(const File&) = delete;
    File(File&& other) noexcept : fd(std::exchange(other.fd, -1)) {}
    ~File() { if (fd >= 0) close(fd); }
};

string contents(int fd, bool snapshot = false) {
    struct stat s{};
    io(fstat(fd, &s) == 0 && S_ISREG(s.st_mode) && s.st_size >= 0 && s.st_size <= off_t(limit));
    if (snapshot) io(s.st_uid == geteuid() && (s.st_mode & 07777) == 0600);
    string bytes(size_t(s.st_size) + 1, '\0');
    size_t pos = 0;
    while (pos < bytes.size()) {
        auto n = read(fd, bytes.data() + pos, bytes.size() - pos);
        if (n < 0 && errno == EINTR) continue;
        io(n >= 0);
        if (!n) break;
        pos += size_t(n);
    }
    io(pos == size_t(s.st_size));
    bytes.resize(pos);
    return bytes;
}

constexpr int input_flags = O_RDONLY | O_CLOEXEC | O_NOFOLLOW | O_NONBLOCK;

string read_input(const fs::path& path) {
    require(path.native().find('\0') == string::npos, "invalid path");
    return contents(File(open(path.c_str(), input_flags)).fd);
}

string revision_of(string_view bytes) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    io(SHA256(reinterpret_cast<const unsigned char*>(bytes.data()), bytes.size(), hash) != nullptr);
    constexpr string_view digits = "0123456789abcdef";
    string revision;
    for (int i = 0; i < 8; ++i) {
        revision += digits[hash[i] >> 4];
        revision += digits[hash[i] & 15];
    }
    return revision;
}

struct Number { string_view text; };
struct Json {
    using Object = std::map<string, Json>;
    using Array = std::vector<Json>;
    std::variant<std::monostate, Object, Array, string, Number, bool> value;

    template<class T> const T& as() const {
        auto* p = std::get_if<T>(&value);
        require(p != nullptr, "wrong JSON type");
        return *p;
    }
    const Json& field(const string& key) const {
        const auto& object = as<Object>();
        auto it = object.find(key);
        require(it != object.end(), "missing required field");
        return it->second;
    }
};

struct Decoder {
    string_view rest;

    bool take(char c) {
        if (!rest.starts_with(c)) return false;
        rest.remove_prefix(1);
        return true;
    }
    void space() {
        while (!rest.empty() && string_view(" \n\t\r").contains(rest.front())) rest.remove_prefix(1);
    }
    unsigned hex4() {
        require(rest.size() >= 4);
        unsigned n = 0;
        auto r = std::from_chars(rest.data(), rest.data() + 4, n, 16);
        require(r.ec == std::errc{} && r.ptr == rest.data() + 4);
        rest.remove_prefix(4);
        return n;
    }
    string text() {
        require(take('"'));
        string result;
        while (!take('"')) {
            require(!rest.empty() && static_cast<unsigned char>(rest.front()) >= 32);
            unsigned char c = rest.front();
            rest.remove_prefix(1);
            if (c == '\\') {
                require(!rest.empty());
                auto i = string_view("\"\\/bfnrt").find(rest.front());
                if (i != string_view::npos) {
                    result += "\"\\/\b\f\n\r\t"[i];
                    rest.remove_prefix(1);
                    continue;
                }
                require(take('u'));
                unsigned cp = hex4();
                if (cp >= 0xd800 && cp <= 0xdbff) {
                    require(take('\\') && take('u'));
                    unsigned low = hex4();
                    require(low >= 0xdc00 && low <= 0xdfff);
                    cp = 0x10000 + ((cp - 0xd800) << 10) + low - 0xdc00;
                }
                require(cp != 0 && (cp < 0xd800 || cp > 0xdfff));
                if (cp < 128) result += char(cp);
                else {
                    int n = cp < 0x800 ? 1 : cp < 0x10000 ? 2 : 3;
                    result += char((n == 1 ? 0xc0 : n == 2 ? 0xe0 : 0xf0) | (cp >> (6 * n)));
                    while (n > 0) result += char(0x80 | ((cp >> (6 * --n)) & 63));
                }
            } else {
                result += char(c);
                if (c < 128) continue;
                require(c >= 0xc2 && c <= 0xf4);
                int n = c < 0xe0 ? 1 : c < 0xf0 ? 2 : 3;
                require(rest.size() >= size_t(n));
                unsigned char first = rest.front();
                require((c != 0xe0 || first >= 0xa0) && (c != 0xed || first < 0xa0) &&
                        (c != 0xf0 || first >= 0x90) && (c != 0xf4 || first < 0x90));
                while (n-- > 0) {
                    require((rest.front() & 0xc0) == 0x80);
                    result += rest.front();
                    rest.remove_prefix(1);
                }
            }
        }
        return result;
    }
    void digits() {
        auto start = rest.size();
        while (!rest.empty() && rest.front() >= '0' && rest.front() <= '9') rest.remove_prefix(1);
        require(rest.size() != start);
    }
    Json value(unsigned depth = 0) {
        space();
        require(depth <= 32 && !rest.empty());
        if (take('{')) {
            Json::Object object;
            space();
            if (!take('}')) {
                do {
                    space();
                    auto key = text();
                    space();
                    require(take(':'));
                    require(object.emplace(std::move(key), value(depth + 1)).second, "duplicate key");
                    space();
                } while (take(','));
                require(take('}'));
            }
            return {std::move(object)};
        }
        if (take('[')) {
            Json::Array array;
            space();
            if (!take(']')) {
                do {
                    array.push_back(value(depth + 1));
                    space();
                } while (take(','));
                require(take(']'));
            }
            return {std::move(array)};
        }
        if (rest.front() == '"') return {text()};
        if (rest.starts_with("true")) { rest.remove_prefix(4); return {true}; }
        if (rest.starts_with("false")) { rest.remove_prefix(5); return {false}; }
        if (rest.starts_with("null")) { rest.remove_prefix(4); return {}; }
        auto start = rest;
        take('-');
        if (!take('0')) digits();
        if (take('.')) digits();
        if (take('e') || take('E')) {
            if (!take('+')) take('-');
            digits();
        }
        return {Number{start.substr(0, start.size() - rest.size())}};
    }
};

Json parse(string_view bytes) {
    if (bytes.starts_with("\xef\xbb\xbf")) bytes.remove_prefix(3);
    Decoder decoder{bytes};
    auto root = decoder.value();
    decoder.space();
    require(decoder.rest.empty());
    return root;
}

string quote(string_view text) {
    string result = "\"";
    for (unsigned char c : text) {
        require(c >= 32 && c != 127, "control character in setting");
        if (c == '"' || c == '\\') result += '\\';
        result += char(c);
    }
    return result + '"';
}

void valid_id(string_view id) {
    require(!id.empty() && id.size() <= 64 && id.front() >= 'a' && id.front() <= 'z' &&
            id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-") == string_view::npos,
            "invalid profile ID");
}

void valid_revision(string_view revision) {
    require(revision.size() == 16 && revision.find_first_not_of("0123456789abcdef") == string_view::npos,
            "invalid revision");
}

void version(const Json& json) {
    require(json.field("schema_version").as<Number>().text == "1", "unsupported schema version");
}

template<class T> T number(const Json& json, T min, T max) {
    auto text = json.as<Number>().text;
    T value{};
    auto end = text.data() + text.size();
    auto r = std::from_chars(text.data(), end, value);
    require(r.ec == std::errc{} && r.ptr == end && value >= min && value <= max,
            "invalid serving setting");
    return value;
}

bool supported(string_view key) {
    constexpr string_view names[] = {"host", "port", "parallel", "batch_groups", "max_queue",
                                     "queue_timeout", "offline", "batch_telemetry"};
    return std::ranges::find(names, key) != std::end(names);
}

Setting setting(const string& key, const Json& value) {
    require(supported(key), "unknown serving setting");
    if (key == "host") {
        const auto& host = value.as<string>();
        require(!host.empty() && host.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.:[]%_-") == string::npos,
                "invalid host");
        return host;
    }
    if (key == "port") return number(value, 0, 65535);
    if (key == "max_queue") return number(value, 0, 4096);
    if (key == "queue_timeout") return number(value, 0.1, 600.0);
    if (key == "offline" || key == "batch_telemetry") return value.as<bool>();
    if (key == "batch_groups" && std::holds_alternative<string>(value.value)) {
        require(value.as<string>() == "auto", "invalid batch groups");
        return value.as<string>();
    }
    return number(value, 1, 1024);
}

Profile decode(string_view bytes, bool native) {
    auto root = parse(bytes);
    version(root);
    const auto& fields = root.as<Json::Object>();
    if (native) require(root.field("format").as<string>() == "cata.profile", "not a Cata snapshot");
    require(fields.size() == 4u + native + fields.contains("hand_set"), "unknown profile field");
    Profile profile;
    profile.id = root.field("id").as<string>();
    valid_id(profile.id);
    const auto& path = root.field("source_config").as<string>();
    profile.source_config = path;
    string lower = path;
    for (char& c : lower) if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    require(profile.source_config.is_absolute() && !lower.contains("bearer ") &&
            std::ranges::none_of(path, [](unsigned char c) { return c < 32 || c == 127; }),
            "invalid source path");
    for (const auto& [key, value] : root.field("overrides").as<Json::Object>())
        profile.overrides.emplace(key, setting(key, value));
    if (fields.contains("hand_set")) {
        for (const auto& item : root.field("hand_set").as<Json::Array>()) {
            const auto& key = item.as<string>();
            require(supported(key) && profile.hand_set.insert(key).second, "invalid hand_set");
        }
    }
    profile.revision = revision_of(bytes);
    return profile;
}

string encode(const Profile& profile) {
    string out = "{\"format\":\"cata.profile\",\"schema_version\":1,\"id\":" + quote(profile.id) +
                 ",\"source_config\":" + quote(profile.source_config.native()) + ",\"overrides\":{";
    for (const auto& [key, value] : profile.overrides) {
        if (out.back() != '{') out += ',';
        out += quote(key) + ':';
        if (auto* s = std::get_if<string>(&value)) out += quote(*s);
        else if (auto* b = std::get_if<bool>(&value)) out += *b ? "true" : "false";
        else if (auto* n = std::get_if<int>(&value)) out += std::to_string(*n);
        else {
            char buffer[64];
            auto r = std::to_chars(buffer, buffer + sizeof buffer, std::get<double>(value));
            require(r.ec == std::errc{});
            out.append(buffer, r.ptr);
        }
    }
    out += "},\"hand_set\":[";
    for (const auto& key : profile.hand_set) {
        if (out.back() != '[') out += ',';
        out += quote(key);
    }
    out += "]}\n";
    require(out.size() <= limit, "snapshot too large");
    return out;
}

File open_store(const fs::path& directory, bool create) {
    require(!directory.filename().empty() && directory.filename() != "." && directory.filename() != ".." &&
            directory.native().find('\0') == string::npos, "use a dedicated store directory");
    if (create && mkdir(directory.c_str(), 0700) != 0) io(errno == EEXIST);
    File dir(open(directory.c_str(), input_flags | O_DIRECTORY));
    struct stat s{};
    io(fstat(dir.fd, &s) == 0 && s.st_uid == geteuid() && (s.st_mode & 07777) == 0700);
    io(flock(dir.fd, LOCK_EX) == 0);
    return dir;
}

string filename(const string& id, const string& revision = {}) {
    valid_id(id);
    if (revision.empty()) return id + ".cata.json";
    valid_revision(revision);
    return id + "." + revision + ".cata.json";
}

std::optional<Profile> snapshot(int dir, const string& id, const string& revision = {}) {
    int fd = openat(dir, filename(id, revision).c_str(), input_flags);
    if (fd < 0 && errno == ENOENT) return std::nullopt;
    File file(fd);
    auto profile = decode(contents(file.fd, true), true);
    require(profile.id == id && (revision.empty() || profile.revision == revision), "snapshot identity mismatch");
    return profile;
}

void write_bytes(int fd, string_view data) {
    while (!data.empty()) {
        auto n = write(fd, data.data(), data.size());
        if (n < 0 && errno == EINTR) continue;
        io(n > 0);
        data.remove_prefix(size_t(n));
    }
}

#ifdef CATA_PROFILES_PROBE
bool interrupt_publication = false;
#endif

Profile publish(int dir, const Profile& profile, const string& previous = {}) {
    auto data = encode(profile);
    auto name = filename(profile.id);
    string stage = "/proc/self/fd/" + std::to_string(dir) + "/.profile-XXXXXX";
    File temp(mkostemp(stage.data(), O_CLOEXEC));
    try {
        io(fchmod(temp.fd, 0600) == 0);
        write_bytes(temp.fd, data);
        io(fsync(temp.fd) == 0);
        io(close(std::exchange(temp.fd, -1)) == 0);
        if (!previous.empty()) {
            auto archive = filename(profile.id, previous);
            if (linkat(dir, name.c_str(), dir, archive.c_str(), 0) != 0) {
                io(errno == EEXIST);
                io(snapshot(dir, profile.id, previous).has_value());
            }
            io(fsync(dir) == 0);
        }
#ifdef CATA_PROFILES_PROBE
        if (interrupt_publication) std::_Exit(86);
#endif
        io(renameat(AT_FDCWD, stage.c_str(), dir, name.c_str()) == 0);
    } catch (const Failure&) {
        unlink(stage.c_str());
        throw;
    }
    if (fsync(dir) != 0) throw Failure(Error::durability, "snapshot replaced, directory sync failed");
    auto saved = snapshot(dir, profile.id);
    io(saved && saved->revision == revision_of(data));
    return std::move(*saved);
}

}

Launch read_launch(const Profile& profile) {
    auto bytes = read_input(profile.source_config);
    auto config = parse(bytes);
    if (config.as<Json::Object>().contains("schema_version")) version(config);
    Launch launch{config.field("exe").as<string>(), config.field("tokenizer").as<string>(), {}};
    require(!launch.exe.empty() && !launch.tokenizer.empty(), "empty launch path");
    for (const auto& arg : config.field("args").as<Json::Array>()) launch.args.push_back(arg.as<string>());
    return launch;
}

Profile Store::import_profile(const fs::path& input) const {
    auto profile = decode(read_input(input), false);
    if (input.parent_path().parent_path().filename() == ".history") {
        require(input.parent_path().filename() == profile.id && input.filename() == profile.revision + ".json",
                "history identity mismatch");
    } else require(input.filename() == profile.id + ".json", "profile ID mismatch");
    read_launch(profile);
    auto dir = open_store(directory, true);
    if (auto saved = snapshot(dir.fd, profile.id)) {
        if (encode(*saved) != encode(profile))
            throw Failure(Error::conflict, "different snapshot already exists");
        return std::move(*saved);
    }
    return publish(dir.fd, profile);
}

Profile Store::load(const string& id, const string& revision) const {
    auto dir = open_store(directory, false);
    auto saved = snapshot(dir.fd, id);
    if (!revision.empty() && (!saved || saved->revision != revision)) saved = snapshot(dir.fd, id, revision);
    io(saved.has_value());
    return std::move(*saved);
}

Profile Store::set(const string& id, const string& assignment) const {
    auto eq = assignment.find('=');
    require(eq != string::npos, "expected KEY=VALUE");
    auto key = assignment.substr(0, eq);
    auto raw = assignment.substr(eq + 1);
    auto value = setting(key, key == "host" || (key == "batch_groups" && raw == "auto") ? Json{raw} : parse(raw));
    auto dir = open_store(directory, false);
    auto current = snapshot(dir.fd, id);
    io(current.has_value());
    read_launch(*current);
    if (current->hand_set.contains(key) && current->overrides.contains(key) && current->overrides.at(key) == value)
        return std::move(*current);
    current->overrides.insert_or_assign(key, std::move(value));
    current->hand_set.insert(key);
    return publish(dir.fd, *current, current->revision);
}

#ifdef CATA_PROFILES_PROBE
namespace {

void measure() {
    auto base = (fs::current_path() / ".cata-tmp-XXXXXXXXXX").string();
    io(mkdtemp(base.data()) != nullptr);
    fs::path root(base);
    auto config = root / "run.json";
    auto input = root / "launch-demo.json";
    auto fixture = [](const fs::path& path, string_view bytes) {
        File file(open(path.c_str(), O_WRONLY | O_CLOEXEC | O_CREAT | O_EXCL, 0600));
        write_bytes(file.fd, bytes);
    };
    fixture(config, R"({"exe":"component:demo","tokenizer":"demo.tok","args":["--model","demo.gguf"]})");
    fixture(input, R"({"schema_version":1,"id":"launch-demo","source_config":)" + quote(config.native()) +
                   R"(,"overrides":{"host":"127.0.0.1","port":8123,"parallel":4},"hand_set":["port"]})");
    Store store{root / "store"};
    std::cout << "ready\n" << std::flush;
    string command;
    require(bool(std::getline(std::cin, command)) && command == "go", "expected go");
    store.import_profile(input);
    auto profile = store.load("launch-demo");
    auto launch = read_launch(profile);
    require(profile.source_config == config && profile.hand_set == std::set<string>{"port"} &&
            profile.overrides == std::map<string, Setting>{{"host", string("127.0.0.1")}, {"port", 8123}, {"parallel", 4}} &&
            launch.exe == "component:demo" && launch.tokenizer == "demo.tok" &&
            launch.args == std::vector<string>{"--model", "demo.gguf"}, "launch mismatch");
    std::cout << "done 1 0 " << profile.id << '.' << std::get<int>(profile.overrides.at("port"))
              << '.' << std::get<int>(profile.overrides.at("parallel")) << '\n' << std::flush;
    fs::remove_all(root);
}

}
#endif
}

#ifdef CATA_PROFILES_PROBE
int main(int argc, char** argv) {
    using namespace cata::profiles;
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--measure") {
            measure();
            return 0;
        }
        require(argc == 4 || argc == 5, "expected import, show or set");
        std::string_view action = argv[1];
        Store store{argv[2]};
        Profile result;
        if (action == "import" && argc == 4) result = store.import_profile(argv[3]);
        else if (action == "show") result = store.load(argv[3], argc == 5 ? argv[4] : "");
        else if ((action == "set" || action == "--interrupt") && argc == 5) {
            interrupt_publication = action == "--interrupt";
            result = store.set(argv[3], argv[4]);
        } else throw Failure(Error::invalid, "invalid command");
        auto json = encode(result);
        json.pop_back();
        std::cout << "{\"revision\":\"" << result.revision << "\",\"profile\":" << json << "}\n";
        return 0;
    } catch (const Failure& error) {
        std::cerr << error.what() << '\n';
        return static_cast<int>(error.code);
    } catch (const std::filesystem::filesystem_error&) {
        std::cerr << "fixture storage unavailable\n";
        return 5;
    }
}
#endif
