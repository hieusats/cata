cmake_minimum_required(VERSION 3.21)

get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
if(DEFINED C008_ORACLE AND NOT IS_ABSOLUTE "${C008_ORACLE}")
    message(FATAL_ERROR "C008_ORACLE must be an absolute path to the comparison helper")
endif()
execute_process(COMMAND mktemp -d .cata-tmp-XXXXXXXXXX
    OUTPUT_VARIABLE name OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
set(temp "${CMAKE_CURRENT_BINARY_DIR}/${name}")
if(NOT DEFINED C008_CXX)
    find_program(C008_CXX NAMES c++ g++ clang++ REQUIRED)
endif()
if(NOT DEFINED C008_READER)
    execute_process(COMMAND "${CMAKE_COMMAND}" -S "${root}" -B "${temp}/build"
        "-DCMAKE_CXX_COMPILER=${C008_CXX}" -DCMAKE_BUILD_TYPE=Release COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${CMAKE_COMMAND}" --build "${temp}/build" --target C008
        COMMAND_ERROR_IS_FATAL ANY)
    set(C008_READER "${temp}/build/cata-gguf-preflight")
endif()

file(WRITE "${temp}/fixtures.cpp" [=[
#include <cstdint>
#include <fstream>
#include <string>
#include <string_view>
#include <utility>

using namespace std::literals;
using std::uint64_t;
struct Fixture {
    std::ofstream out;
    Fixture(const std::string& name, uint64_t keys = 1, uint64_t tensors = 0, unsigned version = 3)
        : out(name + ".gguf", std::ios::binary) {
        out.exceptions(std::ios::badbit | std::ios::failbit);
        out << "GGUF";
        number(version, 4);
        number(tensors);
        number(keys);
    }
    void number(uint64_t value, unsigned bytes = 8) {
        while (bytes--) {
            out.put(static_cast<char>(value & 255));
            value >>= 8;
        }
    }
    void text(std::string_view value) {
        number(value.size());
        out << value;
    }
    void key(std::string_view name, unsigned type) {
        text(name);
        number(type, 4);
    }
    void array(std::string_view name, unsigned type, uint64_t count) {
        key(name, 9);
        number(type, 4);
        number(count);
    }
    void zeros(uint64_t bytes) {
        out.seekp(bytes - 1, std::ios::cur);
        out.put(0);
    }
};

int main() {
    constexpr auto merges = "tokenizer.ggml.merges";
    for (unsigned count : {2, 532391}) {
        Fixture file(count == 2 ? "two" : "large");
        file.array(merges, 8, count);
        for (unsigned i = 1; i < count; ++i) file.text("a b");
        file.text("c d");
    }
    {
        Fixture file("truncated");
        file.array(merges, 8, 2);
        file.text("a b");
        file.number(3);
        file.out << "c ";
    }
    {
        Fixture file("typed", 29);
        for (unsigned type : {0, 1, 2, 3, 4, 5, 6, 7, 10, 11, 12}) {
            const unsigned bytes = type <= 1 || type == 7 ? 1 : type <= 3 ? 2 : type <= 6 ? 4 : 8;
            file.key("s" + std::to_string(type), type);
            file.number(1, bytes);
            file.array("a" + std::to_string(type), type, 3);
            file.zeros(3 * bytes);
        }
        file.array(merges, 4, 1);
        file.number(42, 4);
        file.array("tokenizer.ggml.tokens", 8, 1);
        file.text("\xff");
        file.key("general.alignment", 4);
        file.number(32, 4);
        file.key("general.alignment", 10);
        file.number(4096);
        file.key("general.architecture", 8);
        file.text("é界\"\\\0\n\t\r"sv);
        file.key("clip.projector_type", 8);
        file.text("test");
        file.key("tokenizer.ggml.model", 8);
        file.text("bpe");
    }
    const std::pair<const char*, const char*> invalid[] = {
        {"invalid-utf8", "\xff"}, {"overlong", "\xc0\x80"}, {"surrogate", "\xed\xa0\x80"},
        {"partial", "\xf0\x90"}, {"out-of-range", "\xf4\x90\x80\x80"}
    };
    for (auto [name, value] : invalid) {
        Fixture file(name);
        file.key("general.architecture", 8);
        file.text(value);
    }
    Fixture("bad-key").key("\x80", 1);
    Fixture("long-key").key(std::string(257, 'k'), 1);
    Fixture("long-string").number(1048577);
    Fixture("wrong-type").key("tokenizer.ggml.model", 0);
    Fixture("unknown").key("field", 13);
    Fixture("empty").array(merges, 8, 0);
    Fixture("nested").array(merges, 9, 0);
    Fixture("over-count").array(merges, 8, 2000001);
    Fixture("huge").array(merges, 10, UINT64_MAX);
    Fixture("short-array").array(merges, 8, 2000000);
    Fixture("short-scalar").array(merges, 12, 4);
    Fixture("version", 0, 0, 2);
    Fixture("keys", 4097);
    Fixture("tensors", 0, 100001);
    Fixture("directory", 0, 1);
    std::ofstream("magic.gguf") << "BAD!";
    {
        Fixture file("alignment");
        file.key("general.alignment", 4);
        file.number(3, 4);
    }
    for (unsigned extra : {0, 1}) {
        Fixture file(extra ? "past-limit" : "at-limit", 5);
        for (int i = 0; i < 4; ++i) {
            file.array("test", 10, 2000000);
            file.zeros(16000000);
        }
        file.array("last", 6, 777175 + extra);
        file.zeros(4 * (777175 + extra));
    }
}
]=])
execute_process(COMMAND "${C008_CXX}" -std=c++17 "${temp}/fixtures.cpp" -o "${temp}/generate"
    COMMAND_ERROR_IS_FATAL ANY)
if(DEFINED C008_FIXTURES)
    if(NOT IS_ABSOLUTE "${C008_FIXTURES}")
        message(FATAL_ERROR "C008_FIXTURES must be an unused absolute directory path")
    endif()
    set(fixtures "${C008_FIXTURES}")
else()
    set(fixtures "${temp}/GGUF thử")
endif()
execute_process(COMMAND mkdir -m 700 -- "${fixtures}" COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${temp}/generate" WORKING_DIRECTORY "${fixtures}" COMMAND_ERROR_IS_FATAL ANY)
file(CREATE_LINK two.gguf "${fixtures}/linked.gguf" SYMBOLIC)
file(CREATE_LINK absent.gguf "${fixtures}/dangling.gguf" SYMBOLIC)
file(MAKE_DIRECTORY "${fixtures}/folder.gguf")

function(check name expected)
    set(readers "${C008_READER}")
    if(DEFINED C008_ORACLE AND NOT name STREQUAL "directory")
        list(APPEND readers "${C008_ORACLE}")
    endif()
    foreach(reader IN LISTS readers)
        execute_process(COMMAND "${reader}" --strata-protocol 1 inspect "${fixtures}/${name}.gguf"
            RESULT_VARIABLE status OUTPUT_VARIABLE out ERROR_VARIABLE err TIMEOUT 15)
        if(NOT status STREQUAL "0" OR NOT out STREQUAL "${expected}\n" OR NOT err STREQUAL "")
            message(FATAL_ERROR "${name} mismatch for ${reader} (${status}): ${out}${err}Expected ${expected}")
        endif()
    endforeach()
endfunction()

function(success name bytes tokens merges architecture projector model)
    check("${name}" "{\"protocol\":1,\"ok\":true,\"result\":{\"architecture\":${architecture},\"projector_type\":${projector},\"tokenizer_model\":${model},\"tokenizer_tokens_present\":${tokens},\"tokenizer_merges_present\":${merges},\"tensor_count_reported\":0,\"tensor_count_scanned\":0,\"tensor_types\":{},\"expert_tensor_types\":{},\"header_bytes_scanned\":${bytes},\"payload_bytes_required\":0,\"payload_extent_valid\":true}}")
endfunction()

function(reject name reason)
    check("${name}" "{\"protocol\":1,\"ok\":false,\"error\":{\"code\":5,\"message\":\"${reason}\"}}")
endfunction()

if(WRONG_EXPECTATION)
    success(two 90 false true null null null)
    message(FATAL_ERROR "Wrong expectation passed")
endif()
success(two 91 false true null null null)
success(linked 91 false true null null null)
success(large 5856370 false true null null null)
success(empty 69 false false null null null)
success(at-limit 67108864 false false null null null)
file(SIZE "${fixtures}/typed.gguf" typed_bytes)
success(typed "${typed_bytes}" true false [=["é界\"\\\u0000\n\t\r"]=] [=["test"]=] [=["bpe"]=])
foreach(name IN ITEMS truncated short-array short-scalar past-limit)
    reject("${name}" "GGUF metadata exceeds the bounded inspection limit")
endforeach()
foreach(name IN ITEMS invalid-utf8 bad-key overlong surrogate partial out-of-range)
    reject("${name}" "GGUF metadata has invalid UTF-8")
endforeach()
foreach(name IN ITEMS huge over-count)
    reject("${name}" "GGUF metadata array exceeds the inspection limit")
endforeach()
foreach(name IN ITEMS keys tensors)
    reject("${name}" "GGUF tensor or metadata count exceeds the inspection limit")
endforeach()
reject(magic "file does not begin with a GGUF header")
reject(version "Strata metadata preflight requires GGUF v3")
reject(long-key "GGUF metadata key is invalid or too long")
reject(long-string "GGUF metadata string is too large to inspect")
reject(wrong-type "GGUF architecture or tokenizer model is not a string")
reject(unknown "GGUF metadata has an unsupported value type")
reject(nested "GGUF metadata has an unsupported array type")
reject(alignment "GGUF tensor alignment is invalid")
reject(directory "GGUF tensor directories require extent validation")
reject(absent "absent.gguf is missing")
reject(folder "GGUF shard must be a regular file")
reject(dangling "dangling.gguf is a link to a file that is not there")

execute_process(COMMAND "${C008_READER}" --strata-protocol 2 inspect "${fixtures}/two.gguf"
    RESULT_VARIABLE status OUTPUT_VARIABLE out ERROR_VARIABLE err TIMEOUT 5)
if(NOT status STREQUAL "2" OR NOT out STREQUAL "" OR NOT err STREQUAL
   "usage: strata-gguf-preflight --strata-protocol 1 inspect <shard.gguf>\n")
    message(FATAL_ERROR "Unexpected usage result (${status}): ${out}${err}")
endif()
file(REMOVE_RECURSE "${temp}")
message(STATUS "C008 passed")
