#include <cata/device.hpp>

#include <iostream>
#include <sstream>
#include <string_view>
#include <utility>

#ifndef CATA_DEVICE_MAIN

#if defined(__linux__)
#include <cstdio>
#include <dlfcn.h>
#include <filesystem>
#include <fstream>
#include <sys/utsname.h>
#elif defined(__APPLE__)
#import <Metal/Metal.h>
#include <mach/mach.h>
#include <sys/sysctl.h>
#include <sys/utsname.h>
#elif defined(_WIN32)
#include <windows.h>
#endif

namespace cata::device {
namespace {

Device cpu() {
    Device host{0};
    host.available = true;
    host.shared_memory = true;
#if defined(__linux__) || defined(__APPLE__)
    utsname info{};
    if (uname(&info) == 0 && info.machine[0]) host.architecture = info.machine;
#endif
#if defined(__linux__)
    std::ifstream mem("/proc/meminfo");
    std::string key, unit;
    std::uint64_t value;
    while (mem >> key >> value >> unit && unit == "kB") {
        if (key == "MemTotal:" && value) host.total_bytes = value * 1024;
        if (key == "MemAvailable:") host.free_bytes = value * 1024;
        if (host.total_bytes && host.free_bytes) break;
    }
#elif defined(__APPLE__)
    std::uint64_t total;
    size_t size = sizeof(total);
    if (sysctlbyname("hw.memsize", &total, &size, nullptr, 0) == 0) host.total_bytes = total;
    vm_statistics64_data_t stats{};
    mach_msg_type_number_t count = HOST_VM_INFO64_COUNT;
    auto port = mach_host_self();
    if (host_statistics64(port, HOST_VM_INFO64, reinterpret_cast<host_info64_t>(&stats), &count) == KERN_SUCCESS)
        host.free_bytes = std::uint64_t(stats.free_count) * vm_page_size;
    mach_port_deallocate(mach_task_self(), port);
#elif defined(_WIN32)
    SYSTEM_INFO info{};
    GetNativeSystemInfo(&info);
    switch (info.wProcessorArchitecture) {
        case PROCESSOR_ARCHITECTURE_AMD64: host.architecture = "x86_64"; break;
        case PROCESSOR_ARCHITECTURE_ARM64: host.architecture = "arm64"; break;
        case PROCESSOR_ARCHITECTURE_INTEL: host.architecture = "x86"; break;
    }
    MEMORYSTATUSEX stats{sizeof(stats)};
    if (GlobalMemoryStatusEx(&stats)) {
        host.total_bytes = stats.ullTotalPhys;
        host.free_bytes = stats.ullAvailPhys;
    }
#endif
    return host;
}

Probe unsupported(Backend backend) {
    return {backend, Status::unsupported_platform, "No native probe for this platform", {}};
}

#if defined(__linux__)

class Runtime {
    void* handle = nullptr;
public:
    explicit Runtime(std::initializer_list<const char*> names) {
        for (auto name : names) {
#ifdef CATA_DEVICE_SYNTHETIC
            auto path = std::string("./synthetic-") + name;
            name = path.c_str();
#endif
            handle = dlopen(name, RTLD_NOW | RTLD_LOCAL);
            if (handle) break;
        }
    }
    Runtime(const Runtime&) = delete;
    Runtime& operator=(const Runtime&) = delete;
    ~Runtime() { if (handle) dlclose(handle); }
    explicit operator bool() const { return handle != nullptr; }

    template<class... Args>
    auto function(const char* name) const {
        return reinterpret_cast<int (*)(Args...)>(dlsym(handle, name));
    }
};

Probe failure(Backend backend, std::string call, int code) {
    return {backend, Status::error, call + " failed (" + std::to_string(code) +
            "). Check driver compatibility and device permissions", {}};
}

void memory(Device& device, std::size_t free, std::size_t total) {
    if (total) device.total_bytes = total;
    if (total && free <= total) device.free_bytes = free;
}

void cuda_device(const Runtime& api, int id, Device& device) {
    auto attribute = api.function<int*, int, int>("cuDeviceGetAttribute");
    int major, minor, integrated, mode;
    if (attribute) {
        constexpr int compute_major = 75, compute_minor = 76, is_integrated = 18, compute_mode = 20;
        if (!attribute(&major, compute_major, id) && !attribute(&minor, compute_minor, id) && major > 0 && minor >= 0)
            device.architecture = "sm_" + std::to_string(major) + std::to_string(minor);
        if (!attribute(&integrated, is_integrated, id)) device.shared_memory = integrated != 0;
        if (!attribute(&mode, compute_mode, id) && mode == 2) device.available = false;
    }
    auto capacity = api.function<std::size_t*, int>("cuDeviceTotalMem_v2");
    std::size_t total = 0, free = 0;
    if (capacity && !capacity(&total, id) && total) device.total_bytes = total;
    if (device.available == false) return;

    auto retain = api.function<void**, int>("cuDevicePrimaryCtxRetain");
    auto release = api.function<int>("cuDevicePrimaryCtxRelease_v2");
    if (!release) release = api.function<int>("cuDevicePrimaryCtxRelease");
    auto push = api.function<void*>("cuCtxPushCurrent_v2");
    auto pop = api.function<void**>("cuCtxPopCurrent_v2");
    auto info = api.function<std::size_t*, std::size_t*>("cuMemGetInfo_v2");
    if (!retain || !release || !push || !pop || !info) return;
    void* context = nullptr;
    if (retain(&context, id)) {
        device.available = false;
        return;
    }
    if (!push(context)) {
        device.available = true;
        if (!info(&free, &total)) memory(device, free, total);
        if (pop(&context)) device.available = false;
    } else {
        device.available = false;
    }
    if (release(id)) device.available = false;
}

std::optional<std::string> hip_architecture(const Runtime& api, int id) {
    auto pci = api.function<char*, int, int>("hipDeviceGetPCIBusId");
    char address[32]{};
    unsigned domain, bus, slot, function;
    if (!pci || pci(address, sizeof(address), id) ||
        std::sscanf(address, "%x:%x:%x.%x", &domain, &bus, &slot, &function) != 4) return {};
    const unsigned location = (bus << 8) | (slot << 3) | function;
#ifdef CATA_DEVICE_SYNTHETIC
    constexpr auto nodes = "./synthetic-nodes";
#else
    constexpr auto nodes = "/sys/class/kfd/kfd/topology/nodes";
#endif
    std::error_code ec;
    for (std::filesystem::directory_iterator it(nodes, ec), end; !ec && it != end; it.increment(ec)) {
        std::ifstream properties(it->path() / "properties");
        std::string key;
        std::uint64_t value, version = 0, simd = 0;
        std::optional<std::uint64_t> segment, device;
        while (properties >> key >> value) {
            if (key == "gfx_target_version") version = value;
            if (key == "simd_count") simd = value;
            if (key == "domain") segment = value;
            if (key == "location_id") device = value;
        }
        if (segment == domain && device == location && simd && version >= 10000) {
            std::ostringstream arch;
            arch << "gfx" << version / 10000 << std::hex << version / 100 % 100 << version % 100;
            return arch.str();
        }
    }
    return {};
}

void hip_device(const Runtime& api, int id, Device& device) {
    device.architecture = hip_architecture(api, id);
    auto attribute = api.function<int*, int, int>("hipDeviceGetAttribute");
    constexpr int hip_integrated = 16;
    int integrated;
    if (attribute && !attribute(&integrated, hip_integrated, id)) device.shared_memory = integrated != 0;
    auto capacity = api.function<std::size_t*, int>("hipDeviceTotalMem");
    std::size_t total = 0, free = 0;
    if (capacity && !capacity(&total, id) && total) device.total_bytes = total;
    auto current = api.function<int*>("hipGetDevice");
    auto select = api.function<int>("hipSetDevice");
    auto info = api.function<std::size_t*, std::size_t*>("hipMemGetInfo");
    int previous;
    if (!current || !select || !info || current(&previous)) return;
    if (select(id)) {
        device.available = false;
        return;
    }
    device.available = true;
    if (!info(&free, &total)) memory(device, free, total);
    if (select(previous)) device.available = false;
}

Probe gpu(Backend backend) {
    const bool cuda = backend == Backend::cuda;
    const Runtime api(cuda ? std::initializer_list<const char*>{"libcuda.so.1"}
                           : std::initializer_list<const char*>{"libamdhip64.so.7", "libamdhip64.so.6", "libamdhip64.so"});
    if (!api) return {backend, Status::missing_runtime, cuda ?
        "Install or expose the NVIDIA driver (libcuda.so.1)" : "Install or expose ROCm HIP (libamdhip64.so)", {}};
    auto init = api.function<unsigned>(cuda ? "cuInit" : "hipInit");
    auto count = api.function<int*>(cuda ? "cuDeviceGetCount" : "hipGetDeviceCount");
    auto get = api.function<int*, int>(cuda ? "cuDeviceGet" : "hipDeviceGet");
    if (!init || !count || !get) return {backend, Status::error, "Install a compatible driver with device enumeration support", {}};
    int size = 0;
    int code = init(0);
    const char* call = cuda ? "cuInit" : "hipInit";
    if (!code) {
        code = count(&size);
        call = cuda ? "cuDeviceGetCount" : "hipGetDeviceCount";
    }
    constexpr int no_device = 100;
    if (code == no_device || (!code && !size)) return {backend, Status::no_visible_devices, {}, {}};
    if (code || size < 0) return failure(backend, call, code);
    Probe probe{backend, Status::available, {}, {}};
    for (int ordinal = 0; ordinal < size; ++ordinal) {
        int id;
        if (int result = get(&id, ordinal)) return failure(backend, cuda ? "cuDeviceGet" : "hipDeviceGet", result);
        Device device{static_cast<unsigned>(ordinal)};
        if (cuda) cuda_device(api, id, device);
        else hip_device(api, id, device);
        probe.devices.push_back(std::move(device));
    }
    return probe;
}

namespace level_zero {
using U32 = std::uint32_t;
using U64 = std::uint64_t;
using Handle = void*;

struct IpVersion {
    U32 type = 0x1000f;
    void* next = nullptr;
    U32 version = 0;
};
struct Properties {
    U32 type = 3;
    void* next;
    U32 kind, vendor, device, flags, subdevice, clock;
    U64 max_allocation;
    U32 topology[7];
    U64 resolution;
    U32 timestamp_bits[2];
    unsigned char uuid[16];
    char name[256];
};
struct MemoryProperties {
    U32 type = 7;
    void* next;
    U32 flags, clock, bus_width;
    U64 total;
    char name[256];
};
struct Address {
    U32 domain, bus, device, function;
    bool operator==(const Address&) const = default;
};
struct PciProperties {
    U32 type;
    void* next;
    Address address;
    int generation, width;
    std::int64_t bandwidth;
    unsigned char counters[3];
};
struct MemoryState {
    U32 type = 0x1e;
    void* next;
    U32 health;
    U64 free, size;
};

template<class... Args>
bool handles(std::vector<Handle>& result, int (*enumerate)(Args...), auto... args) {
    U32 count = 0;
    if (!enumerate || enumerate(args..., &count, nullptr)) return false;
    result.resize(count);
    if (count && (enumerate(args..., &count, result.data()) || count > result.size())) return false;
    result.resize(count);
    return true;
}

void local_memory(const Runtime& api, Handle handle, Device& device) {
    auto properties = api.function<Handle, U32*, MemoryProperties*>("zeDeviceGetMemoryProperties");
    U32 count = 0;
    MemoryProperties region{};
    if (properties && !properties(handle, &count, nullptr) && count == 1 &&
        !properties(handle, &count, &region) && count == 1 && region.total) device.total_bytes = region.total;

    auto pci = api.function<Handle, PciProperties*>("zeDevicePciGetPropertiesExt");
    auto init = api.function<U32>("zesInit");
    auto drivers = api.function<U32*, Handle*>("zesDriverGet");
    auto devices = api.function<Handle, U32*, Handle*>("zesDeviceGet");
    auto address = api.function<Handle, PciProperties*>("zesDevicePciGetProperties");
    auto modules = api.function<Handle, U32*, Handle*>("zesDeviceEnumMemoryModules");
    auto state = api.function<Handle, MemoryState*>("zesMemoryGetState");
    PciProperties target{0x10008};
    std::vector<Handle> roots, cards, banks;
    if (!pci || !init || !address || !state || pci(handle, &target) || init(0) || !handles(roots, drivers)) return;
    for (auto root : roots) {
        if (!handles(cards, devices, root)) continue;
        for (auto card : cards) {
            PciProperties candidate{2};
            if (address(card, &candidate) || candidate.address != target.address) continue;
            if (!handles(banks, modules, card) || banks.size() != 1) return;
            MemoryState reading{};
            if (state(banks.front(), &reading)) return;
            if (device.total_bytes && reading.free <= *device.total_bytes && reading.size == *device.total_bytes)
                device.free_bytes = reading.free;
            return;
        }
    }
}

Probe intel(const Device& host) {
    constexpr auto backend = Backend::sycl;
    const Runtime api{"libze_loader.so.1"};
    if (!api) return {backend, Status::missing_runtime, "Install or expose Intel Level Zero (libze_loader.so.1)", {}};
    auto init = api.function<U32>("zeInit");
    auto drivers = api.function<U32*, Handle*>("zeDriverGet");
    auto devices = api.function<Handle, U32*, Handle*>("zeDeviceGet");
    auto properties = api.function<Handle, Properties*>("zeDeviceGetProperties");
    auto status = api.function<Handle>("zeDeviceGetStatus");
    if (!init || !properties) return {backend, Status::error, "Install a compatible Level Zero loader", {}};
    constexpr U32 gpu_only = 1;
    if (int code = init(gpu_only)) return failure(backend, "zeInit", code);
    std::vector<Handle> roots, cards;
    if (!handles(roots, drivers) || roots.empty())
        return {backend, Status::error, "Check the Intel GPU driver and Level Zero loader", {}};
    Probe probe{backend, Status::no_visible_devices, {}, {}};
    for (auto root : roots) {
        if (!handles(cards, devices, root)) return {backend, Status::error, "Check Level Zero device permissions", {}};
        for (auto card : cards) {
            IpVersion ip;
            Properties props{};
            props.next = &ip;
            int code = properties(card, &props);
            constexpr int unsupported_feature = 0x78000003, invalid_argument = 0x78000004;
            constexpr int invalid_enum = 0x7800000c, unsupported_enum = 0x7800000d;
            if (code == unsupported_feature || code == invalid_argument || code == invalid_enum || code == unsupported_enum) {
                props = Properties{};
                ip = IpVersion{};
                code = properties(card, &props);
            }
            if (code) return failure(backend, "zeDeviceGetProperties", code);
            if (props.kind != 1 || props.vendor != 0x8086) continue;
            Device device{static_cast<unsigned>(probe.devices.size())};
            if (status) device.available = status(card) == 0;
            if (ip.version) device.architecture = "ip_" + std::to_string(ip.version);
            device.shared_memory = (props.flags & 1) != 0;
            if (*device.shared_memory) {
                device.total_bytes = host.total_bytes;
                device.free_bytes = host.free_bytes;
            } else if (!(props.flags & 2)) {
                local_memory(api, card, device);
            }
            probe.devices.push_back(std::move(device));
            probe.status = Status::available;
        }
    }
    return probe;
}
}
#elif defined(__APPLE__)
Probe metal(const Device& host) {
    Probe probe{Backend::metal, Status::no_visible_devices, {}, {}};
    @autoreleasepool {
        for (id<MTLDevice> gpu in MTLCopyAllDevices()) {
            Device device{static_cast<unsigned>(probe.devices.size())};
            device.available = true;
            if (@available(macOS 13.0, *)) {
                if (auto name = gpu.architecture.name.UTF8String) device.architecture = name;
            }
            if (@available(macOS 10.15, *)) device.shared_memory = gpu.hasUnifiedMemory;
            if (device.shared_memory.value_or(false)) {
                device.total_bytes = host.total_bytes;
                device.free_bytes = host.free_bytes;
            }
            probe.devices.push_back(std::move(device));
            probe.status = Status::available;
        }
    }
    return probe;
}
#endif
}

std::vector<Probe> inspect() {
    const auto host = cpu();
    return {{Backend::cpu, Status::available, {}, {host}},
#if defined(__linux__)
            gpu(Backend::cuda), gpu(Backend::hip), level_zero::intel(host),
#else
            unsupported(Backend::cuda), unsupported(Backend::hip), unsupported(Backend::sycl),
#endif
#if defined(__APPLE__)
            metal(host)};
#else
            unsupported(Backend::metal)};
#endif
}
}
#endif

#if defined(CATA_DEVICE_MAIN) || defined(CATA_DEVICE_SYNTHETIC)
namespace {
using namespace cata::device;

void text(std::string_view value) {
    std::cout << '"';
    for (unsigned char c : value) {
        if (c == '"' || c == '\\') std::cout << '\\';
        std::cout << static_cast<char>(c < 32 ? '?' : c);
    }
    std::cout << '"';
}

void field(const auto& value) {
    if (value) std::cout << *value;
    else std::cout << "null";
}

void report(const std::vector<Probe>& probes) {
    constexpr const char* backends[]{"cpu", "cuda", "hip", "sycl", "metal"};
    constexpr const char* statuses[]{"available", "no_visible_devices", "missing_runtime", "unsupported_platform", "error"};
#ifdef CATA_DEVICE_SYNTHETIC
    std::cout << "{\"source\":\"synthetic\"";
#else
    std::cout << "{\"source\":\"native\"";
#endif
    std::cout << std::boolalpha << ",\"backends\":[";
    for (const auto& probe : probes) {
        if (&probe != &probes.front()) std::cout << ',';
        std::cout << "{\"backend\":\"" << backends[static_cast<unsigned>(probe.backend)]
                  << "\",\"status\":\"" << statuses[static_cast<unsigned>(probe.status)] << "\",\"diagnostic\":";
        text(probe.diagnostic);
        std::cout << ",\"devices\":[";
        for (const auto& device : probe.devices) {
            if (&device != &probe.devices.front()) std::cout << ',';
            std::cout << "{\"ordinal\":" << device.ordinal << ",\"available\":";
            field(device.available);
            std::cout << ",\"architecture\":";
            if (device.architecture) text(*device.architecture);
            else std::cout << "null";
            std::cout << ",\"total_bytes\":";
            field(device.total_bytes);
            std::cout << ",\"free_bytes\":";
            field(device.free_bytes);
            std::cout << ",\"shared_memory\":";
            field(device.shared_memory);
            std::cout << '}';
        }
        std::cout << "]}";
    }
    std::cout << "]}\n";
}

#ifndef CATA_DEVICE_SYNTHETIC
int measure() {
    std::cout << "ready" << std::endl;
    std::string command;
    if (!std::getline(std::cin, command) || command != "go" || std::cin.eof()) {
        std::cerr << "Expected go followed by a newline\n";
        return 2;
    }
    auto probes = inspect();
    const auto& cpu = probes.front().devices.front();
    if (!cpu.architecture || !cpu.total_bytes || !cpu.free_bytes || *cpu.free_bytes > *cpu.total_bytes) {
        std::cerr << "CPU architecture or memory unavailable\n";
        return 1;
    }
    for (const auto& probe : probes) {
        if (probe.backend != Backend::cpu && (!probe.devices.empty() || probe.status == Status::available ||
                                              probe.status == Status::error)) {
            std::cerr << "Expected no visible accelerators and no probe errors. Inspect the inventory first.\n";
            return 1;
        }
    }
    std::cout << "done 1 0 cpu-no-visible-accelerators" << std::endl;
    return std::cout ? 0 : 1;
}
#endif
}

int main(int argc, char** argv) {
    if (argc == 1) {
        report(cata::device::inspect());
        return std::cout.flush() ? 0 : 1;
    }
#ifndef CATA_DEVICE_SYNTHETIC
    if (argc == 2 && std::string_view(argv[1]) == "--measure") return measure();
#endif
    std::cerr << "Usage: " << argv[0] << " [--measure]\n";
    return 2;
}
#endif
