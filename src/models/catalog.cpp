#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <filesystem>
#include <iostream>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <sys/stat.h>
#include <unistd.h>
#include <utility>
#include <vector>

namespace {
using std::string;
using std::string_view;
using std::filesystem::path;

constexpr string_view reference =
#include "C031.inc"
;

struct Error {
    int code;
    const char* message;
};

void require(bool ok, const char* message = "invalid catalog") {
    if (!ok) throw Error{2, message};
}

void io(bool ok) {
    if (!ok) throw Error{5, "check the private directory, file mode and storage"};
}

struct File {
    int fd;
    explicit File(int fd) : fd(fd) { io(fd >= 0); }
    File(const File&) = delete;
    ~File() { if (fd >= 0) close(fd); }
};

string read_file(const path& name, size_t limit, bool private_file = false) {
    File file(open(name.c_str(), O_RDONLY | O_NOFOLLOW | O_NONBLOCK | O_CLOEXEC));
    struct stat s{};
    io(fstat(file.fd, &s) == 0 && S_ISREG(s.st_mode) && s.st_size >= 0 && size_t(s.st_size) <= limit);
    if (private_file) io(s.st_uid == geteuid() && (s.st_mode & 07777) == 0600 && s.st_nlink == 1);
    string data(size_t(s.st_size) + 1, '\0');
    size_t pos = 0;
    while (pos < data.size()) {
        auto n = read(file.fd, data.data() + pos, data.size() - pos);
        if (n < 0 && errno == EINTR) continue;
        io(n >= 0);
        if (!n) break;
        pos += size_t(n);
    }
    io(pos == size_t(s.st_size));
    data.resize(pos);
    return data;
}

struct Node {
    string_view raw;
    std::map<string_view, Node> fields;
    std::vector<Node> items;

    const Node& operator[](string_view key) const {
        auto it = fields.find(key);
        require(it != fields.end(), "missing catalog field");
        return it->second;
    }
    string_view text() const {
        require(raw.starts_with('"'));
        return raw.substr(1, raw.size() - 2);
    }
};

struct Reader {
    string_view input;

    void skip() {
        auto n = input.find_first_not_of(" \t\r\n");
        input.remove_prefix(std::min(n, input.size()));
    }
    bool take(char c) {
        skip();
        if (!input.starts_with(c)) return false;
        input.remove_prefix(1);
        return true;
    }
    string_view quoted() {
        require(take('"'));
        auto n = input.find('"');
        require(n != string_view::npos);
        auto s = input.substr(0, n);
        for (char c : s) require(c >= ' ' && c <= '~' && c != '\\');
        input.remove_prefix(n + 1);
        return s;
    }
    Node read(unsigned depth = 0) {
        skip();
        require(depth < 12 && !input.empty());
        auto start = input;
        Node node;
        if (take('{')) {
            do {
                auto key = quoted();
                require(take(':'));
                require(node.fields.emplace(key, read(depth + 1)).second, "duplicate catalog field");
            } while (take(','));
            require(take('}'));
        } else if (take('[')) {
            if (!take(']')) {
                do node.items.push_back(read(depth + 1)); while (take(','));
                require(take(']'));
            }
        } else if (input.starts_with('"')) {
            quoted();
        } else if (input.starts_with("null")) {
            input.remove_prefix(4);
        } else {
            auto n = input.find_first_not_of("0123456789");
            require(n > 0 && n <= 20 && (n == 1 || input.front() != '0'));
            input.remove_prefix(n);
        }
        node.raw = start.substr(0, start.size() - input.size());
        return node;
    }
    Node document() {
        auto result = read();
        skip();
        require(input.empty());
        return result;
    }
};

void compare(Node& pinned, const Node& supplied) {
    if (pinned.raw == supplied.raw) return;
    if (pinned.raw.starts_with('{')) {
        require(supplied.raw.starts_with('{'));
        for (const auto& [key, value] : supplied.fields) require(pinned.fields.contains(key));
        for (auto& [key, value] : pinned.fields) {
            if (key == "sha256") {
                if (!supplied.fields.contains(key) || supplied[key].raw != value.raw) value.raw = "null";
            } else {
                compare(value, supplied[key]);
            }
        }
    } else {
        require(pinned.raw.starts_with('[') && supplied.raw.starts_with('[') &&
                pinned.items.size() == supplied.items.size(), "catalog differs from the compiled pin");
        for (size_t i = 0; i < pinned.items.size(); ++i) compare(pinned.items[i], supplied.items[i]);
    }
}

struct Key {
    string_view family, provider, build;
    bool operator==(const Key&) const = default;
};

struct Artifact {
    const Node& file;
    const Node& source;
    string_view digest() const {
        auto it = file.fields.find("sha256");
        if (it == file.fields.end()) return "null";
        auto raw = it->second.raw;
        if (raw.size() != 66 || !raw.starts_with('"')) return "null";
        return it->second.text().find_first_not_of("0123456789abcdef") == string_view::npos ? raw : "null";
    }
};

struct Variant {
    Key key;
    const Node& group;
    const Node& build;
    const Node& source;
    std::vector<Artifact> files;
    size_t payload_count;

    bool gated() const { return build["consent"].raw != "null"; }
    string snapshot() const {
        return "cata.catalog.1\n" + string(key.family) + '\n' + string(key.provider) + '\n' + string(key.build) +
               '\n' + string(build["quant"].text()) + '\n' + string(source["repo"].text()) + '\n' +
               string(source["revision"].text()) + '\n' + string(build["consent"].raw) + '\n';
    }
    void print(bool details) const {
        auto listed = [&](string_view field) {
            return std::ranges::any_of(group[field].items, [&](const Node& name) { return name.text() == key.build; });
        };
        auto complete = std::ranges::all_of(files, [](const Artifact& f) { return f.digest() != "null"; });
        std::cout << "{\"parent\":" << group["parent"].raw << ",\"family\":" << group["family"].raw
                  << ",\"provider\":" << group["provider"].raw << ",\"build\":" << build["build"].raw
                  << ",\"quant\":" << build["quant"].raw << ",\"revision\":" << source["revision"].raw
                  << ",\"layout\":" << build["layout"].raw << ",\"payload_count\":" << payload_count
                  << ",\"candidates\":" << group["candidates"].raw << std::boolalpha
                  << ",\"metal_menu\":" << listed("metal_menu") << ",\"windows_sycl_menu\":" << listed("windows_sycl_menu")
                  << ",\"consent_required\":" << gated() << ",\"digest_status\":\"" << (complete ? "pinned" : "unverified")
                  << "\",\"verification\":\"unverified\"";
        if (details) {
            std::cout << ",\"repo\":" << source["repo"].raw << ",\"consent\":" << build["consent"].raw
                      << ",\"expert_types\":" << build["expert_types"].raw << ",\"files\":[";
            for (size_t i = 0; i < files.size(); ++i) {
                const auto& [f, origin] = files[i];
                if (i) std::cout << ',';
                std::cout << "{\"name\":" << f["name"].raw << ",\"role\":" << f["role"].raw
                          << ",\"repo\":" << origin["repo"].raw << ",\"revision\":" << origin["revision"].raw
                          << ",\"bytes\":" << f["bytes"].raw
                          << ",\"sha256\":" << files[i].digest() << '}';
            }
            std::cout << ']';
        }
        std::cout << '}';
    }
};

using Catalog = std::vector<Variant>;

Catalog index_catalog(const Node& data) {
    Catalog catalog;
    const auto& sources = data["sources"];
    for (const auto& group : data["groups"].items) {
        for (const auto& build : group["variants"].items) {
            Key key{group["family"].text(), group["provider"].text(), build["build"].text()};
            require(std::ranges::find(catalog, key, &Variant::key) == catalog.end(), "duplicate selection");
            const auto& source = sources[build["source"].text()];
            Variant row{key, group, build, source, {}, 0};
            for (const auto& file : build["files"].items) row.files.push_back({file, source});
            if (build["layout"].text() == "ready-pack") {
                for (const auto& file : data["pack_shared"].items) row.files.push_back({file, source});
            }
            row.payload_count = row.files.size();
            for (const auto& file : data["companions"][group["companions"].text()].items) {
                auto id = file["source"].text();
                row.files.push_back({file, sources[id]});
            }
            catalog.push_back(std::move(row));
        }
    }
    return catalog;
}

const Variant& lookup(const Catalog& catalog, Key key) {
    auto found = std::ranges::find(catalog, key, &Variant::key);
    require(found != catalog.end(), "unknown family, provider or build; use list");
    return *found;
}

struct Store {
    path directory;
    path saved;
    File dir;
    explicit Store(const path& root) : directory(root), saved(root / "selection"),
        dir(open(root.c_str(), O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC)) {
        struct stat s{};
        io(root.has_filename() && fstat(dir.fd, &s) == 0 && s.st_uid == geteuid() && (s.st_mode & 07777) == 0700);
    }
    const Variant& reload(const Catalog& catalog) const {
        auto state = read_file(saved, 1024, true);
        string_view remaining = state;
        auto field = [&] {
            auto end = remaining.find('\n');
            require(end != string_view::npos, "incomplete selection; inspect and select again");
            auto value = remaining.substr(0, end);
            remaining.remove_prefix(end + 1);
            return value;
        };
        require(field() == "cata.catalog.1", "unknown selection version");
        const auto& variant = lookup(catalog, {field(), field(), field()});
        require(variant.snapshot() == state, "stale selection; inspect and select again");
        return variant;
    }
    const Variant& select(const Catalog& catalog, Key key, bool consent) const {
        const auto& variant = lookup(catalog, key);
        if (variant.gated() && !consent) throw Error{3, "consent required; inspect the terms first"};
        require(variant.gated() == consent, "unexpected consent flag");
        auto state = variant.snapshot();
        struct stat s{};
        if (lstat(saved.c_str(), &s) == 0) {
            if (read_file(saved, 1024, true) == state) return variant;
        } else io(errno == ENOENT);
        auto temp = (directory / ".selection-XXXXXX").string();
        File file(mkstemp(temp.data()));
        bool ok = write(file.fd, state.data(), state.size()) == ssize_t(state.size()) && fsync(file.fd) == 0;
        if (close(file.fd) != 0) ok = false;
        file.fd = -1;
        if (!ok || rename(temp.c_str(), saved.c_str()) != 0) {
            unlink(temp.c_str());
            throw Error{5, "could not save selection"};
        }
        if (fsync(dir.fd) != 0) throw Error{7, "selection replaced; check storage and reload"};
        return variant;
    }
};

void measure(const Catalog& catalog, string_view action) {
    require(action == "roundtrip" || action == "select" || action == "reload", "unknown measurement");
    struct Fixture {
        char root[32] = ".cata-tmp-XXXXXX";
        Fixture() { io(mkdtemp(root) != nullptr); }
        ~Fixture() { unlink((string(root) + "/selection").c_str()); rmdir(root); }
    } fixture;
    constexpr Key key{"qwen", "ISTA-DASLab", "IQ3_S"};
    if (action == "reload") Store(fixture.root).select(catalog, key, false);
    std::cout << "ready" << std::endl;
    string line;
    require(bool(std::getline(std::cin, line)) && !std::cin.eof() && line == "go", "expected go");
    const Variant* result = nullptr;
    if (action != "reload") result = &Store(fixture.root).select(catalog, key, false);
    if (action != "select") result = &Store(fixture.root).reload(catalog);
    require(result->key == key && result->source["revision"].text() == "ed59f92082b1e93c0e96d60a8b11aab089b52f09",
            "unexpected saved selection");
    std::cout << "done 1 0 " << result->key.family << '.' << result->key.provider << '.' << result->key.build << std::endl;
}

void run(std::span<char*> args) {
    auto data = Reader{reference}.document();
    if (args.size() >= 2 && string_view(args[0]) == "--catalog") {
        auto input = read_file(args[1], 256 * 1024);
        compare(data, Reader{input}.document());
        args = args.subspan(2);
    }
    auto catalog = index_catalog(data);
    auto cmd = args.empty() ? string_view{} : string_view(args.front());
    if (cmd == "list" && args.size() == 1) {
        std::cout << '[';
        for (size_t i = 0; i < catalog.size(); ++i) {
            if (i) std::cout << ",\n";
            catalog[i].print(false);
        }
        std::cout << ']';
    } else if (cmd == "inspect" && args.size() == 4) {
        lookup(catalog, {args[1], args[2], args[3]}).print(true);
    } else if (cmd == "select" && (args.size() == 5 || (args.size() == 6 && string_view(args[5]) == "--consent"))) {
        Store(args[1]).select(catalog, {args[2], args[3], args[4]}, args.size() == 6).print(false);
    } else if (cmd == "reload" && args.size() == 2) {
        Store(args[1]).reload(catalog).print(false);
    } else if (cmd == "--measure" && args.size() <= 2) {
        measure(catalog, args.size() == 2 ? args[1] : "roundtrip");
        return;
    } else {
        throw Error{2, "usage: cata-catalog [--catalog FILE] list | inspect FAMILY PROVIDER BUILD | select STORE FAMILY PROVIDER BUILD [--consent] | reload STORE | --measure [select|reload]"};
    }
    std::cout << '\n';
}
}

int main(int argc, char** argv) {
    try {
        run({argv + 1, size_t(argc - 1)});
        std::cout.flush();
        io(bool(std::cout));
        return 0;
    } catch (const Error& e) {
        std::cerr << e.message << '\n';
        return e.code;
    }
}
