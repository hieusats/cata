add_library(cata-cache STATIC "${PROJECT_SOURCE_DIR}/src/runtime/cache.cpp")
target_link_libraries(cata-cache PUBLIC cata-host)
set_target_properties(cata-cache PROPERTIES CXX_EXTENSIONS OFF)

add_executable(C026 "${PROJECT_SOURCE_DIR}/src/runtime/cache.cpp")
target_compile_definitions(C026 PRIVATE CATA_CACHE_PROBE)
target_link_libraries(C026 PRIVATE cata-cache)
set_target_properties(C026 PROPERTIES OUTPUT_NAME cata-cache CXX_EXTENSIONS OFF)
cata_module(C026 DEPENDS C017 C018 TEST "${CMAKE_COMMAND}"
    "-DPROBE=$<TARGET_FILE:C026>" "-DINKLING=$<TARGET_FILE:C018>" -P "${PROJECT_SOURCE_DIR}/tests/C026.cmake")
