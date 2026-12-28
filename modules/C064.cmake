find_package(Qt6 QUIET COMPONENTS Widgets Test)
if(NOT Qt6_FOUND)
    set(missing "C064 requires Qt 6 Widgets and Qt Test development files. Configure again after provisioning Qt.")
    add_custom_target(C064 COMMAND "${CMAKE_COMMAND}" -E echo "${missing}"
        COMMAND "${CMAKE_COMMAND}" -E false VERBATIM)
    cata_module(C064 DEPENDS C004 C014 TEST "${CMAKE_COMMAND}"
        "-DQT_ERROR=${missing}" -P "${PROJECT_SOURCE_DIR}/tests/C064.cmake")
    message(STATUS "${missing}")
    return()
endif()

add_library(cata-window STATIC "${PROJECT_SOURCE_DIR}/desktop/window.cpp")
target_link_libraries(cata-window PUBLIC Qt6::Widgets)
target_compile_features(cata-window PUBLIC cxx_std_20)
add_executable(C064 "${PROJECT_SOURCE_DIR}/desktop/main.cpp")
add_executable(cata-desktop-test "${PROJECT_SOURCE_DIR}/desktop/main.cpp")
set_target_properties(cata-window C064 cata-desktop-test PROPERTIES CXX_EXTENSIONS OFF)
set_target_properties(C064 PROPERTIES OUTPUT_NAME cata-desktop)
target_link_libraries(C064 PRIVATE cata-window)
target_compile_definitions(cata-desktop-test PRIVATE CATA_DESKTOP_TEST)
target_link_libraries(cata-desktop-test PRIVATE cata-window Qt6::Test)
add_dependencies(C064 cata-desktop-test)
cata_module(C064 DEPENDS C004 C014 TEST "${CMAKE_COMMAND}"
    "-DPROBE=$<TARGET_FILE:cata-desktop-test>" -P "${PROJECT_SOURCE_DIR}/tests/C064.cmake")
