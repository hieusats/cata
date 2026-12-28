cmake_minimum_required(VERSION 3.24)
if(DEFINED C018_WORK)
    if(NOT IS_ABSOLUTE "${C018_WORK}" OR C018_WORK MATCHES "[;\n\r]")
        message(FATAL_ERROR "Use an absent absolute C018_WORK directory")
    endif()
    execute_process(COMMAND mkdir -m 700 -- "${C018_WORK}" COMMAND_ERROR_IS_FATAL ANY)
    set(work "${C018_WORK}")
else()
    execute_process(COMMAND mktemp -d -t cata-inkling.XXXXXXXXXX OUTPUT_VARIABLE work
        OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
endif()
message(STATUS "Private C018 workspace: ${work}")
include("${CMAKE_CURRENT_LIST_DIR}/../engines/cpu/inkling.cmake")

if(NOT DEFINED PROBE)
    execute_process(COMMAND "${CMAKE_COMMAND}" -S "${root}" -B "${work}/cata" -G Ninja
        -DCMAKE_BUILD_TYPE=Release COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${CMAKE_COMMAND}" --build "${work}/cata" --target C018 --parallel 2
        COMMAND_ERROR_IS_FATAL ANY)
    set(PROBE "${work}/cata/cata-inkling")
endif()

find_program(python NAMES python3 REQUIRED)
execute_process(COMMAND "${python}" -I -B -c "import numpy, zstandard" RESULT_VARIABLE missing ERROR_QUIET)
if(NOT missing STREQUAL "0")
    file(WRITE "${work}/requirements.txt" [=[
numpy==2.2.6 ; python_version < '3.14' --hash=sha256:ba10f8411898fc418a521833e014a77d3ca01c15b0c6cdcce6a0d2897e6dbbdf --hash=sha256:fd83c01228a688733f1ded5201c678f0c53ecc1006ffbc404db9f7a899ac6249 --hash=sha256:1bc23a79bfabc5d056d106f9befb8d50c31ced2fbc70eedb8155aec74a45798f
numpy==2.3.5 ; python_version == '3.14' --hash=sha256:fffe29a1ef00883599d1dc2c51aa2e5d80afe49523c261a74933df395c15c520
zstandard==0.25.0 --hash=sha256:9300d02ea7c6506f00e627e287e0492a5eb0371ec1670ae852fefffa6164b072 --hash=sha256:5a56ba0db2d244117ed744dfa8f6f5b366e14148e00de44723413b2f3938a902 --hash=sha256:8e735494da3db08694d26480f1493ad2cf86e99bdd53e8e9771b2752a5c0246a --hash=sha256:e09bb6252b6476d8d56100e8147b803befa9a12cea144bbe629dd508800d1ad0
]=])
    execute_process(COMMAND "${python}" -I -B -m pip --isolated --disable-pip-version-check --no-cache-dir
        install --no-input --no-deps --only-binary=:all: --require-hashes --target "${work}/packages"
        -r "${work}/requirements.txt" TIMEOUT 120 COMMAND_ERROR_IS_FATAL ANY)
endif()
set(ENV{OPENBLAS_NUM_THREADS} 1)
set(ENV{OMP_NUM_THREADS} 2)
set(ENV{OMP_DYNAMIC} FALSE)
execute_process(COMMAND "${python}" -I -B -c [=[
import ast, hashlib, json, struct, sys
from pathlib import Path
sys.path.insert(0, sys.argv[1])
path = Path(sys.argv[2])
tree = ast.parse(path.read_bytes(), str(path))
name = '_build_mini_inkling_strata'
fn, = [node for node in tree.body if isinstance(node, ast.FunctionDef) and node.name == name]
namespace = dict(Path=Path, hashlib=hashlib, json=json, struct=struct)
exec(compile(ast.Module(body=[fn], type_ignores=[]), str(path), 'exec'), namespace)
namespace[name](Path('mini.strata'), Path('vision.strata'))
]=] "${work}/packages" "${source}/terminal/serve/test_inkling_e2e.py"
    WORKING_DIRECTORY "${build}" TIMEOUT 60 COMMAND_ERROR_IS_FATAL ANY)
file(SHA256 "${build}/mini.strata" model)
if(NOT model STREQUAL "98d2706a4b95a0115dd9afaa69f2285ff6e08e58fb0e8502619bac4225c99874")
    message(FATAL_ERROR "Unexpected synthetic fixture SHA-256: ${model}")
endif()
message(STATUS "mini.strata SHA-256 ${model}")

file(WRITE "${work}/input" "go\n")
function(check label status expected)
    execute_process(COMMAND "${PROBE}" "${build}" ${ARGN} INPUT_FILE "${work}/input"
        RESULT_VARIABLE code OUTPUT_VARIABLE out ERROR_VARIABLE err TIMEOUT 75)
    if(NOT code STREQUAL "${status}" OR NOT out STREQUAL expected OR
       (status EQUAL 2 AND NOT err STREQUAL "invalid token ID: expected 0 through 249\n"))
        message(FATAL_ERROR "${label} mismatch. Exit ${code}, stdout [${out}], stderr [${err}]")
    endif()
    message(STATUS "${label} exit ${code} [${out}]")
endfunction()
set(primary "163 14 135 222\n")
if(WRONG_EXPECTATION)
    set(primary "163 14 135 221\n")
endif()
set(progress "(PP [^\n]*\n)*")
set(finish "[0-9.]+ [0-9.]+ length 0 0 0")
inkling_reference("23,24,25,26" "${progress}T 163\nT 14\nT 135\nT 222\nDONE 4 4 ${finish}")
check(primary 0 "${primary}" 23 24 25 26)
foreach(id RANGE 23 54)
    list(APPEND long_prompt ${id})
endforeach()
list(JOIN long_prompt "," csv)
inkling_reference("${csv}" "${progress}T 3\nT 7\nT 198\nT 126\nDONE 4 32 ${finish}")
check(long 0 "3 7 198 126\n" ${long_prompt})
check(restart 0 "${primary}" 23 24 25 26)
check(padding 2 "" 250)
check(malformed 2 "" 25x)
check(measure 0 "ready\ndone 4 0 163.14.135.222\n" --measure 23 24 25 26)

inkling_reference("25x" "ERR bad token id list")
message(STATUS "C018 passed")
