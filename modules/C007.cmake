add_executable(C007 "${PROJECT_SOURCE_DIR}/tools/perf/main.cpp")
target_compile_features(C007 PRIVATE cxx_std_23)
set_target_properties(C007 PROPERTIES OUTPUT_NAME cata-measure CXX_EXTENSIONS OFF)
cata_module(C007 DEPENDS C004 TEST "${CMAKE_COMMAND}"
    "-DMEASURE=$<TARGET_FILE:C007>" -P "${PROJECT_SOURCE_DIR}/tests/C007.cmake")
