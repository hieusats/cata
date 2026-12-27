add_library(cata-frames STATIC "${PROJECT_SOURCE_DIR}/src/worker/frames.cpp")
target_include_directories(cata-frames PUBLIC "${PROJECT_SOURCE_DIR}/include")
target_compile_features(cata-frames PUBLIC cxx_std_23)
set_target_properties(cata-frames PROPERTIES CXX_EXTENSIONS OFF)

add_executable(C016 "${PROJECT_SOURCE_DIR}/src/worker/frames.cpp")
target_compile_definitions(C016 PRIVATE CATA_FRAME_PROBE)
target_link_libraries(C016 PRIVATE cata-frames)
set_target_properties(C016 PROPERTIES OUTPUT_NAME cata-frames CXX_EXTENSIONS OFF)
cata_module(C016 DEPENDS C004 TEST "${CMAKE_COMMAND}"
    "-DPROBE=$<TARGET_FILE:C016>" -P "${PROJECT_SOURCE_DIR}/tests/C016.cmake")
