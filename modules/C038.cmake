add_executable(C038 "${PROJECT_SOURCE_DIR}/src/http/listener.cpp" "${PROJECT_SOURCE_DIR}/src/http/routes.cpp")
target_link_libraries(C038 PRIVATE cata-host)
set_target_properties(C038 PROPERTIES OUTPUT_NAME cata-http CXX_EXTENSIONS OFF)
cata_module(C038 DEPENDS C017 TEST "${CMAKE_COMMAND}"
    "-DPROBE=$<TARGET_FILE:C038>" -P "${PROJECT_SOURCE_DIR}/tests/C038.cmake")
