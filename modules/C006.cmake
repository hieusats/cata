if(CATA_REPRODUCE)
    target_compile_options(C004 PRIVATE
        "-ffile-prefix-map=${PROJECT_SOURCE_DIR}=/src"
        "-ffile-prefix-map=${PROJECT_BINARY_DIR}=/build")
endif()

add_custom_target(C006
    COMMAND "${CMAKE_COMMAND}" -P "${PROJECT_SOURCE_DIR}/cmake/Reproduce.cmake"
    VERBATIM)
cata_module(C006 DEPENDS C004 TEST "${CMAKE_COMMAND}" -P "${PROJECT_SOURCE_DIR}/tests/C006.cmake")
