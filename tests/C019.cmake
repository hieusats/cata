cmake_minimum_required(VERSION 3.21)

function(expect operation expected)
    string(JSON actual ${operation} "${report}" ${ARGN})
    if(NOT "${actual}" STREQUAL "${expected}")
        message(FATAL_ERROR "${operation} ${ARGN}: expected '${expected}', got '${actual}' in ${report}")
    endif()
endfunction()

function(no_accelerators)
    foreach(index RANGE 1 4)
        expect(LENGTH 0 backends ${index} devices)
    endforeach()
endfunction()

if(DEFINED CONTROL_REPORT)
    file(READ "${CONTROL_REPORT}" report)
    expect(LENGTH 1 backends 1 devices)
    return()
endif()

set(cases cpu hidden missing pair unknown failure hip intel native)
if(DEFINED CASE)
    if(NOT CASE IN_LIST cases)
        message(FATAL_ERROR "Choose one of ${cases}")
    endif()
    set(cases "${CASE}")
endif()
if(WRONG_EXPECTATION AND NOT "cpu" IN_LIST cases)
    message(FATAL_ERROR "Use the cpu case for the failing control")
endif()
get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
execute_process(COMMAND mktemp -d .cata-tmp-XXXXXXXXXX
    OUTPUT_VARIABLE name OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
set(temp "${CMAKE_CURRENT_BINARY_DIR}/${name}")
set(work "${temp}/thử thiết bị")
file(MAKE_DIRECTORY "${work}")

function(inventory source directory)
    execute_process(COMMAND ${ARGN} WORKING_DIRECTORY "${directory}" TIMEOUT 15
        RESULT_VARIABLE code OUTPUT_VARIABLE report ERROR_VARIABLE error OUTPUT_STRIP_TRAILING_WHITESPACE)
    if(NOT code STREQUAL "0")
        message(FATAL_ERROR "${source} exit ${code}: ${error}${report}")
    endif()
    message(STATUS "${scenario} exit ${code} ${report}")
    expect(GET "${source}" source)
    expect(LENGTH 5 backends)
    set(index 0)
    foreach(backend IN ITEMS cpu cuda hip sycl metal)
        expect(GET "${backend}" backends ${index} backend)
        math(EXPR index "${index} + 1")
    endforeach()
    expect(GET available backends 0 status)
    expect(LENGTH 1 backends 0 devices)
    expect(GET 0 backends 0 devices 0 ordinal)
    expect(GET ON backends 0 devices 0 available)
    expect(GET ON backends 0 devices 0 shared_memory)
    expect(TYPE STRING backends 0 devices 0 architecture)
    foreach(field IN ITEMS total_bytes free_bytes)
        expect(TYPE NUMBER backends 0 devices 0 ${field})
        string(JSON ${field} GET "${report}" backends 0 devices 0 ${field})
    endforeach()
    if(total_bytes LESS_EQUAL 0 OR free_bytes LESS 0 OR free_bytes GREATER total_bytes)
        message(FATAL_ERROR "Invalid CPU memory in ${report}")
    endif()
    set(report "${report}" PARENT_SCOPE)
endfunction()

if(NOT cases STREQUAL "native")
    if(NOT CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
        message(FATAL_ERROR "Synthetic adapter tests require Linux")
    endif()
    if(NOT DEFINED CXX)
        set(CXX c++)
    endif()
    set(synthetic "${work}/synthetic-device")
    execute_process(COMMAND "${CXX}" -std=c++20 -DCATA_DEVICE_SYNTHETIC "-I${root}/include"
        "${root}/src/device/inventory.cpp" -ldl -o "${synthetic}" COMMAND_ERROR_IS_FATAL ANY)
    file(WRITE "${work}/adapter.cpp" [=[
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string_view>

namespace {
using U32 = std::uint32_t;
constexpr std::size_t GiB = 1ULL << 30;
struct Card { int major, minor; std::size_t free, total; };
Card cards[]{{8, 6, 3 * GiB, 8 * GiB}, {9, 0, 11 * GiB, 16 * GiB}};
Card* current = nullptr;
std::string_view scenario() { return std::getenv("SYNTHETIC_CASE"); }
std::string_view mask() {
    auto value = std::getenv("CUDA_VISIBLE_DEVICES");
    return value ? value : "";
}
}
extern "C" {
int cuInit(unsigned) { return scenario() == "failure" ? 803 : 0; }
int cuDeviceGetCount(int* count) {
    *count = mask().empty() ? 0 : mask() == "1" ? 1 : 2;
    return 0;
}
int cuDeviceGet(int* id, int ordinal) {
    *id = mask() == "1" ? 1 : ordinal;
    return 0;
}
int cuDeviceGetAttribute(int* value, int key, int id) {
    if (scenario() == "unknown") {
        if (key != 20) return 1;
        *value = id == 1 ? 2 : 0;
        return 0;
    }
    switch (key) {
        case 75: *value = cards[id].major; break;
        case 76: *value = cards[id].minor; break;
        case 18: case 20: *value = 0; break;
        default: return 1;
    }
    return 0;
}
int cuDeviceTotalMem_v2(std::size_t* total, int id) { *total = cards[id].total; return 0; }
int cuDevicePrimaryCtxRetain(void** context, int id) { *context = &cards[id]; return 0; }
int cuDevicePrimaryCtxRelease_v2(int) { return 0; }
int cuCtxPushCurrent_v2(void* context) { current = static_cast<Card*>(context); return 0; }
int cuCtxPopCurrent_v2(void** context) { *context = current; current = nullptr; return 0; }
int cuMemGetInfo_v2(std::size_t* free, std::size_t* total) {
    if (!current || scenario() == "unknown") return 1;
    *free = current->free;
    *total = current->total;
    return 0;
}
int hipInit(unsigned) { return 0; }
int hipGetDeviceCount(int* count) { *count = 1; return 0; }
int hipDeviceGet(int* id, int ordinal) { *id = ordinal; return 0; }
int hipDeviceGetPCIBusId(char* text, int size, int) {
    std::snprintf(text, size, "0000:03:00.0");
    return 0;
}
int hipGetDevice(int* id) { *id = 0; return 0; }
int hipSetDevice(int id) { return id != 0; }
int hipMemGetInfo(std::size_t* free, std::size_t* total) { *free = 0; *total = 4 * GiB; return 0; }
int zeInit(U32) { return 0; }
int zeDriverGet(U32* count, void** roots) { *count = 1; if (roots) *roots = cards; return 0; }
int zeDeviceGet(void*, U32* count, void** devices) {
    *count = 2;
    if (devices) { devices[0] = cards; devices[1] = cards + 1; }
    return 0;
}
struct Properties { U32 type; void* next; U32 kind, vendor, device, flags; };
int zeDeviceGetProperties(void* device, Properties* props) {
    if (props->next) return 0x78000003;
    props->kind = 1;
    props->vendor = 0x8086;
    props->flags = device == cards ? 1 : 0;
    return 0;
}
}
]=])
    execute_process(COMMAND "${CXX}" -std=c++20 -shared -fPIC "${work}/adapter.cpp"
        -o "${work}/adapter.so" COMMAND_ERROR_IS_FATAL ANY)
endif()

function(check_card ordinal arch free total)
    set(path backends 1 devices ${ordinal})
    expect(GET ${ordinal} ${path} ordinal)
    expect(GET ON ${path} available)
    expect(GET OFF ${path} shared_memory)
    expect(GET ${arch} ${path} architecture)
    expect(GET ${free} ${path} free_bytes)
    expect(GET ${total} ${path} total_bytes)
endfunction()

foreach(scenario IN LISTS cases)
    set(dir "${work}/${scenario}")
    file(MAKE_DIRECTORY "${dir}")
    if(scenario STREQUAL "native")
        if(NOT DEFINED DEVICE)
            execute_process(COMMAND "${CMAKE_COMMAND}" -S "${root}" -B "${temp}/build" -G Ninja
                -DCMAKE_BUILD_TYPE=Release COMMAND_ERROR_IS_FATAL ANY)
            execute_process(COMMAND "${CMAKE_COMMAND}" --build "${temp}/build" --target C019
                COMMAND_ERROR_IS_FATAL ANY)
            set(DEVICE "${temp}/build/cata-device")
        endif()
        inventory(native "${dir}" "${DEVICE}")
        set(cpu_only ON)
        foreach(index RANGE 1 4)
            string(JSON count LENGTH "${report}" backends ${index} devices)
            string(JSON status GET "${report}" backends ${index} status)
            if(count OR status STREQUAL "error")
                set(cpu_only OFF)
            endif()
        endforeach()
        if(REQUIRE_CPU_ONLY)
            no_accelerators()
            if(NOT cpu_only)
                message(FATAL_ERROR "CPU-only proof requires successful enumeration or absent runtimes: ${report}")
            endif()
        endif()
        file(WRITE "${dir}/request" "go\n")
        execute_process(COMMAND "${DEVICE}" --measure INPUT_FILE "${dir}/request" TIMEOUT 15
            RESULT_VARIABLE code OUTPUT_VARIABLE output ERROR_VARIABLE error)
        if(cpu_only)
            if(NOT code STREQUAL "0" OR NOT output STREQUAL "ready\ndone 1 0 cpu-no-visible-accelerators\n")
                message(FATAL_ERROR "CPU probe failed: ${code} ${error}${output}")
            endif()
        elseif(NOT code STREQUAL "1" OR NOT output STREQUAL "ready\n")
            message(FATAL_ERROR "Expected CPU-only probe rejection: ${code} ${error}${output}")
        endif()
        execute_process(COMMAND "${DEVICE}" --invalid TIMEOUT 5
            RESULT_VARIABLE code OUTPUT_VARIABLE output ERROR_VARIABLE error)
        if(NOT code STREQUAL "2" OR NOT output STREQUAL "" OR NOT error MATCHES "Usage:")
            message(FATAL_ERROR "Unexpected argument handling: ${code} ${error}${output}")
        endif()
        file(WRITE "${dir}/request" "go")
        execute_process(COMMAND "${DEVICE}" --measure INPUT_FILE "${dir}/request" TIMEOUT 5
            RESULT_VARIABLE code OUTPUT_VARIABLE output ERROR_VARIABLE error)
        if(NOT code STREQUAL "2" OR NOT output STREQUAL "ready\n" OR NOT error MATCHES "Expected go")
            message(FATAL_ERROR "Malformed request was not rejected: ${code} ${error}${output}")
        endif()
        continue()
    endif()

    set(mask "0,1")
    if(scenario STREQUAL "cpu")
        set(mask "")
    elseif(scenario STREQUAL "hidden")
        set(mask "1")
    endif()
    if(scenario STREQUAL "hip")
        file(CREATE_LINK "${work}/adapter.so" "${dir}/synthetic-libamdhip64.so.6")
        file(MAKE_DIRECTORY "${dir}/synthetic-nodes/1")
        file(WRITE "${dir}/synthetic-nodes/1/properties"
            "simd_count 64\nlocal_mem_size 8589934592\ndomain 0\nlocation_id 768\ngfx_target_version 90010\n")
    elseif(scenario STREQUAL "intel")
        file(CREATE_LINK "${work}/adapter.so" "${dir}/synthetic-libze_loader.so.1")
    elseif(NOT scenario STREQUAL "missing")
        file(CREATE_LINK "${work}/adapter.so" "${dir}/synthetic-libcuda.so.1")
    endif()
    inventory(synthetic "${dir}" "${CMAKE_COMMAND}" -E env "SYNTHETIC_CASE=${scenario}"
        "CUDA_VISIBLE_DEVICES=${mask}" "${synthetic}")
    expect(GET unsupported_platform backends 4 status)
    if(scenario STREQUAL "cpu")
        no_accelerators()
        expect(GET no_visible_devices backends 1 status)
        file(WRITE "${dir}/cpu.json" "${report}")
        execute_process(COMMAND "${CMAKE_COMMAND}" "-DCONTROL_REPORT=${dir}/cpu.json" -P "${CMAKE_CURRENT_LIST_FILE}"
            RESULT_VARIABLE code ERROR_VARIABLE error)
        if(code STREQUAL "0" OR NOT error MATCHES "expected '1', got '0'")
            message(FATAL_ERROR "The wrong expectation did not fail as required: ${error}")
        endif()
        if(WRONG_EXPECTATION)
            file(REMOVE_RECURSE "${temp}")
            expect(LENGTH 1 backends 1 devices)
        endif()
    elseif(scenario STREQUAL "missing")
        no_accelerators()
        foreach(index RANGE 1 3)
            expect(GET missing_runtime backends ${index} status)
            string(JSON diagnostic GET "${report}" backends ${index} diagnostic)
            if(NOT diagnostic MATCHES "Install or expose .*lib.*[.]so")
                message(FATAL_ERROR "No recovery instruction for backend ${index}: ${diagnostic}")
            endif()
        endforeach()
    elseif(scenario STREQUAL "failure")
        no_accelerators()
        expect(GET error backends 1 status)
        string(JSON diagnostic GET "${report}" backends 1 diagnostic)
        if(NOT diagnostic MATCHES "cuInit.*803.*driver")
            message(FATAL_ERROR "Missing driver failure detail: ${diagnostic}")
        endif()
    elseif(scenario STREQUAL "hip")
        expect(GET available backends 2 status)
        expect(LENGTH 1 backends 2 devices)
        expect(GET gfx90a backends 2 devices 0 architecture)
        expect(GET ON backends 2 devices 0 available)
        expect(GET 0 backends 2 devices 0 free_bytes)
        expect(GET 4294967296 backends 2 devices 0 total_bytes)
        expect(TYPE NULL backends 2 devices 0 shared_memory)
    elseif(scenario STREQUAL "intel")
        expect(GET available backends 3 status)
        expect(LENGTH 2 backends 3 devices)
        expect(GET ON backends 3 devices 0 shared_memory)
        expect(GET OFF backends 3 devices 1 shared_memory)
        foreach(field IN ITEMS total_bytes free_bytes)
            string(JSON host GET "${report}" backends 0 devices 0 ${field})
            expect(GET ${host} backends 3 devices 0 ${field})
            expect(TYPE NULL backends 3 devices 1 ${field})
        endforeach()
        expect(TYPE NULL backends 3 devices 1 available)
        expect(TYPE NULL backends 3 devices 1 architecture)
    elseif(scenario STREQUAL "unknown")
        expect(LENGTH 2 backends 1 devices)
        foreach(index RANGE 0 1)
            foreach(field IN ITEMS free_bytes architecture shared_memory)
                expect(TYPE NULL backends 1 devices ${index} ${field})
            endforeach()
        endforeach()
        expect(GET 8589934592 backends 1 devices 0 total_bytes)
        expect(GET ON backends 1 devices 0 available)
        expect(GET OFF backends 1 devices 1 available)
    elseif(scenario STREQUAL "hidden")
        expect(GET available backends 1 status)
        expect(LENGTH 1 backends 1 devices)
        check_card(0 sm_90 11811160064 17179869184)
    elseif(scenario STREQUAL "pair")
        expect(GET available backends 1 status)
        expect(LENGTH 2 backends 1 devices)
        check_card(0 sm_86 3221225472 8589934592)
        check_card(1 sm_90 11811160064 17179869184)
    endif()
endforeach()
file(REMOVE_RECURSE "${temp}")
message(STATUS "C019 passed")
