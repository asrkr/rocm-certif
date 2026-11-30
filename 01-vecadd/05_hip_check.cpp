#include <cstddef>

#include <hip/hip_runtime.h>

#include "hip_check.hpp"

int main() {
    int* d_buf = nullptr;
    std::size_t bytes = 1000ULL * 1024 * 1024 * 1024;
    HIP_CHECK(hipMalloc(&d_buf, bytes));
    return 0;
}