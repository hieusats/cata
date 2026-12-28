add_library(cata-host STATIC "${PROJECT_SOURCE_DIR}/src/worker/host.cpp")
target_link_libraries(cata-host PUBLIC cata-frames)
set_target_properties(cata-host PROPERTIES CXX_EXTENSIONS OFF)

add_executable(C017 "${PROJECT_SOURCE_DIR}/src/worker/host.cpp")
target_compile_definitions(C017 PRIVATE CATA_HOST_PROBE)
target_link_libraries(C017 PRIVATE cata-host)
set_target_properties(C017 PROPERTIES OUTPUT_NAME cata-host CXX_EXTENSIONS OFF)
cata_module(C017 DEPENDS C016 C014 TEST "${CMAKE_COMMAND}"
    "-DPROBE=$<TARGET_FILE:C017>" -P "${PROJECT_SOURCE_DIR}/tests/C017.cmake")
