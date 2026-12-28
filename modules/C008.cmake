add_executable(C008 src/gguf/reader.cpp src/gguf/reader.hpp)
target_compile_features(C008 PRIVATE cxx_std_17)
set_target_properties(C008 PROPERTIES OUTPUT_NAME cata-gguf-preflight)
cata_module(C008 TEST "${CMAKE_COMMAND}" "-DC008_READER=$<TARGET_FILE:C008>"
    "-DC008_CXX=${CMAKE_CXX_COMPILER}" -P "${PROJECT_SOURCE_DIR}/tests/C008.cmake")
