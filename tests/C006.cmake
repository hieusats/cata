cmake_minimum_required(VERSION 3.21)

get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." REALPATH)
set(script "${root}/cmake/Reproduce.cmake")
execute_process(COMMAND mktemp -d .cata-tmp-XXXXXXXXXX
    OUTPUT_VARIABLE name OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
set(work "${CMAKE_CURRENT_BINARY_DIR}/${name}")
set(pair "${work}/release pair")
execute_process(COMMAND "${CMAKE_COMMAND}" "-DCATA_PAIR=${pair}" -P "${script}"
    WORKING_DIRECTORY "${work}" OUTPUT_VARIABLE log ECHO_OUTPUT_VARIABLE COMMAND_ERROR_IS_FATAL ANY)
file(SHA256 "${pair}/first/cata-smoke" first)
file(SHA256 "${pair}/second/cata-smoke" second)
set(expected "${first}")
if(WRONG_EXPECTATION)
    string(REPEAT "0" 64 expected)
endif()
if(NOT first STREQUAL second OR NOT log MATCHES "Normalized digests agree: ${expected}")
    message(FATAL_ERROR "Unexpected release digest: expected ${expected}, got ${first} and ${second}")
endif()

execute_process(COMMAND dd if=/dev/zero "of=${pair}/second/cata-smoke" bs=1 count=1 conv=notrunc status=none
    COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_COMMAND}" -DCATA_MODE=compare "-DCATA_PAIR=${pair}" -P "${script}"
    RESULT_VARIABLE status ERROR_VARIABLE error)
if(status STREQUAL "0" OR NOT error MATCHES "Release digest mismatch")
    message(FATAL_ERROR "Expected rejection of a changed executable: ${error}")
endif()

function(check_jobs needs blocked)
    set(ENV{CATA_NEEDS} "${needs}")
    execute_process(COMMAND "${CMAKE_COMMAND}" -DCATA_MODE=ready -P "${script}"
        RESULT_VARIABLE status ERROR_VARIABLE error)
    if(blocked STREQUAL "")
        if(NOT status STREQUAL "0")
            message(FATAL_ERROR "Both release jobs succeeded: ${error}")
        endif()
    elseif(status STREQUAL "0" OR NOT error MATCHES "Readiness blocked: ${blocked}")
        message(FATAL_ERROR "Expected ${blocked} to block readiness for ${needs}: ${error}")
    endif()
endfunction()

set(success [=[{"native":{"result":"success"},"reproduce":{"result":"success"}}]=])
check_jobs("${success}" "")
foreach(job IN ITEMS native reproduce)
    string(JSON missing REMOVE "${success}" "${job}")
    check_jobs("${missing}" "${job}")
    foreach(result IN ITEMS skipped cancelled failure)
        string(JSON unsuccessful SET "${success}" "${job}" result "\"${result}\"")
        check_jobs("${unsuccessful}" "${job}")
    endforeach()
endforeach()

set(fork "${work}/Cata thử")
file(COPY "${root}/CMakeLists.txt" "${root}/CMakePresets.json" DESTINATION "${fork}")
file(COPY "${root}/cmake/Modules.cmake" "${script}" DESTINATION "${fork}/cmake")
file(COPY "${root}/modules/C004.cmake" "${root}/modules/C006.cmake" DESTINATION "${fork}/modules")
file(WRITE "${fork}/probe.cmake" [=[
if(DEFINED ENV{GITHUB_TOKEN} OR DEFINED ENV{GH_TOKEN} OR DEFINED ENV{ACTIONS_ID_TOKEN_REQUEST_TOKEN})
    message(FATAL_ERROR "A credential reached the fork")
endif()
if(NOT "$ENV{SOURCE_DATE_EPOCH}" STREQUAL "1704067200" OR NOT "$ENV{LC_ALL}" STREQUAL "C"
   OR NOT "$ENV{TZ}" STREQUAL "UTC")
    message(FATAL_ERROR "Unexpected release environment")
endif()
]=])
file(APPEND "${fork}/CMakeLists.txt" [=[

include("${PROJECT_SOURCE_DIR}/probe.cmake")
if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR NOT CMAKE_BUILD_TYPE STREQUAL "Release")
    message(FATAL_ERROR "Expected GCC Release")
endif()
add_custom_command(TARGET C004 PRE_LINK COMMAND "${CMAKE_COMMAND}" -P "${PROJECT_SOURCE_DIR}/probe.cmake" VERBATIM)
]=])
execute_process(COMMAND "${CMAKE_COMMAND}" -E env GITHUB_TOKEN=synthetic GH_TOKEN=synthetic
    ACTIONS_ID_TOKEN_REQUEST_TOKEN=synthetic "${CMAKE_COMMAND}" -P cmake/Reproduce.cmake
    WORKING_DIRECTORY "${fork}" COMMAND_ERROR_IS_FATAL ANY)
file(REMOVE_RECURSE "${work}")
message(STATUS "C006 passed")
