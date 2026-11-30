#include <hip/hip_runtime.h>
#include <cstddef>
#include <cstdlib>
#include <iostream>

#define HIP_CHECK(appel)                                              \
    do {                                                              \
        hipError_t err_ = (appel);                                    \
        if (err_ != hipSuccess) {                                     \
            std::cerr << "Erreur HIP : " << hipGetErrorString(err_)   \
                      << " (" << __FILE__ << ":" << __LINE__ <<")\n"; \
            std::exit(EXIT_FAILURE);                                  \
        }                                                             \
    } while(0)

int main() {
    int* d_buf = nullptr;
    std::size_t bytes = 1000ULL * 1024 * 1024 * 1024;
    HIP_CHECK(hipMalloc(&d_buf, bytes));
    return 0;
}