add_executable(C018 "${PROJECT_SOURCE_DIR}/engines/cpu/entry.cpp")
target_link_libraries(C018 PRIVATE cata-host)
set_target_properties(C018 PROPERTIES OUTPUT_NAME cata-inkling CXX_EXTENSIONS OFF)
cata_module(C018 DEPENDS C017 TEST "${CMAKE_COMMAND}"
    "-DPROBE=$<TARGET_FILE:C018>" -P "${PROJECT_SOURCE_DIR}/tests/C018.cmake")
