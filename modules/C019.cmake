set(source "${PROJECT_SOURCE_DIR}/src/device/inventory.cpp")
add_library(cata_device STATIC "${source}")
target_compile_features(cata_device PUBLIC cxx_std_20)
target_include_directories(cata_device PUBLIC "${PROJECT_SOURCE_DIR}/include")
if(APPLE)
    target_compile_options(cata_device PRIVATE -x objective-c++ -fobjc-arc)
    target_link_libraries(cata_device PRIVATE "-framework Metal" "-framework Foundation")
elseif(CMAKE_DL_LIBS)
    target_link_libraries(cata_device PRIVATE ${CMAKE_DL_LIBS})
endif()

add_executable(C019 "${source}")
target_compile_definitions(C019 PRIVATE CATA_DEVICE_MAIN)
target_link_libraries(C019 PRIVATE cata_device)
set_target_properties(C019 cata_device PROPERTIES CXX_EXTENSIONS OFF)
set_target_properties(C019 PROPERTIES OUTPUT_NAME cata-device)
cata_module(C019 DEPENDS C004 TEST "${CMAKE_COMMAND}"
    "-DDEVICE=$<TARGET_FILE:C019>" "-DCXX=${CMAKE_CXX_COMPILER}"
    -P "${PROJECT_SOURCE_DIR}/tests/C019.cmake")
