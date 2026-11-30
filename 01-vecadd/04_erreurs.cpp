#include <cstddef>
#include <iostream>

#include <hip/hip_runtime.h>

int main() {
    int* d_buf = nullptr;
    std::size_t bytes = 1000ULL * 1024 * 1024 * 1024;
    hipError_t err = hipMalloc(&d_buf, bytes);
    if (err != hipSuccess) {
        std::cerr << "hipMalloc a échoué : " << hipGetErrorString(err) << "\n";
        return 1;
    }
    return 0;
}