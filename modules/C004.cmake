set(source "${CMAKE_CURRENT_BINARY_DIR}/C004.cpp")
file(GENERATE OUTPUT "${source}" CONTENT [=[
#include <iostream>

int main() {
    std::cout << "Cata native smoke OK\n";
    return std::cout.flush() ? 0 : 1;
}
]=])

add_executable(C004 "${source}")
set_target_properties(C004 PROPERTIES OUTPUT_NAME cata-smoke)
cata_module(C004 TEST C004)
add_custom_target(smoke COMMAND C004 DEPENDS C004 COMMENT "Running C004" VERBATIM)
