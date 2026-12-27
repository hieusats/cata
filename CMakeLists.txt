cmake_minimum_required(VERSION 3.21)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "Use a separate build directory, for example cmake --preset gcc-release")
endif()

project(Cata LANGUAGES CXX)
if(DEFINED CATA_EXPECTED_COMPILER AND NOT CMAKE_CXX_COMPILER_ID STREQUAL CATA_EXPECTED_COMPILER)
    message(FATAL_ERROR "Expected ${CATA_EXPECTED_COMPILER}, found ${CMAKE_CXX_COMPILER_ID} at ${CMAKE_CXX_COMPILER}. Check PATH and configure in a fresh build directory.")
endif()

enable_testing()
include(cmake/Modules.cmake)
cata_load_modules()
