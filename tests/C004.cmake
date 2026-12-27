cmake_minimum_required(VERSION 3.21)

get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
execute_process(COMMAND mktemp -d .cata-tmp-XXXXXXXXXX
    OUTPUT_VARIABLE name OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
set(temp "${CMAKE_CURRENT_BINARY_DIR}/${name}")
set(fixture "${temp}/Cata thử")
file(COPY "${root}/CMakeLists.txt" "${root}/CMakePresets.json" DESTINATION "${fixture}")
file(COPY "${root}/cmake/Modules.cmake" DESTINATION "${fixture}/cmake")
file(COPY "${root}/modules/C004.cmake" DESTINATION "${fixture}/modules")

function(check_smoke directory)
    execute_process(COMMAND "${directory}/cata-smoke" WORKING_DIRECTORY "${directory}"
        OUTPUT_VARIABLE output ERROR_VARIABLE error RESULT_VARIABLE status)
    if(NOT status STREQUAL "0" OR NOT output STREQUAL "Cata native smoke OK\n" OR NOT error STREQUAL "")
        message(FATAL_ERROR "Unexpected smoke result (${status}): ${output}${error}")
    endif()
endfunction()

foreach(preset IN ITEMS gcc-release clang-release)
    execute_process(COMMAND "${CMAKE_COMMAND}" --preset "${preset}"
        WORKING_DIRECTORY "${fixture}" COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${CMAKE_COMMAND}" --build --preset "${preset}" --target smoke
        WORKING_DIRECTORY "${fixture}" OUTPUT_VARIABLE build_log ECHO_OUTPUT_VARIABLE
        COMMAND_ERROR_IS_FATAL ANY)
    if(NOT build_log MATCHES "(^|\n)Cata native smoke OK\n")
        message(FATAL_ERROR "The ${preset} smoke target did not print the expected line")
    endif()
    set(build "${fixture}/out/${preset}")
    check_smoke("${build}")
    execute_process(COMMAND "${CMAKE_CTEST_COMMAND}" --preset "${preset}" -L "^C004$" --output-on-failure
        WORKING_DIRECTORY "${fixture}" COMMAND_ERROR_IS_FATAL ANY)
    file(RENAME "${build}" "${temp}/${preset}")
    check_smoke("${temp}/${preset}")
endforeach()

file(WRITE "${fixture}/modules/C990.cmake" [=[
add_custom_target(C990)
cata_module(C990 DEPENDS C991 TEST C004)
set_tests_properties(C990 PROPERTIES PASS_REGULAR_EXPRESSION "deliberately wrong")
]=])
execute_process(COMMAND "${CMAKE_COMMAND}" --preset gcc-release WORKING_DIRECTORY "${fixture}"
    RESULT_VARIABLE status ERROR_VARIABLE error)
if(status STREQUAL "0" OR NOT error MATCHES "C990 requires missing module C991"
   OR NOT error MATCHES "modules/C991[.]cmake")
    message(FATAL_ERROR "Expected a missing C991 diagnostic for C990: ${error}")
endif()

file(WRITE "${fixture}/modules/C991.cmake" [=[
add_custom_target(C991)
cata_module(C991 DEPENDS C004 TEST C004)
]=])
execute_process(COMMAND "${CMAKE_COMMAND}" --preset gcc-release
    WORKING_DIRECTORY "${fixture}" COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_COMMAND}" --build --preset gcc-release --target C990
    WORKING_DIRECTORY "${fixture}" COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_CTEST_COMMAND}" --preset gcc-release -L "^C991$" --output-on-failure
    WORKING_DIRECTORY "${fixture}" COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_CTEST_COMMAND}" --preset gcc-release -L "^C990$" --output-on-failure
    WORKING_DIRECTORY "${fixture}" RESULT_VARIABLE status OUTPUT_VARIABLE log ERROR_VARIABLE error)
if(status STREQUAL "0" OR NOT log MATCHES "deliberately wrong" OR NOT log MATCHES "Cata native smoke OK")
    message(FATAL_ERROR "Wrong expectation did not reject the real smoke output: ${log}${error}")
endif()

file(REMOVE_RECURSE "${temp}")
message(STATUS "C004 passed")
