#include <cstdio>

static_assert(__cplusplus == 202302L);

int main() {
    return std::printf("{\"cplusplus\":%ld}\n", static_cast<long>(__cplusplus)) < 0;
}
