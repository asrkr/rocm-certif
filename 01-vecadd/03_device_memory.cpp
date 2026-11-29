#include <cstdio>
#include <cstddef>
#include <hip/hip_runtime.h>

int main() {
    std::size_t N = 4;
    int* d_values = nullptr;
    std::size_t bytes = sizeof(int) * N;
    hipError_t status1 = hipMalloc(&d_values, bytes);
    if (status1 != hipSuccess) {
        std::fprintf(stderr, "Erreur à l'allocation : %s\n", hipGetErrorString(status1));
        return 1;
    }
    hipError_t status2 = hipFree(d_values);
    if (status2 != hipSuccess) {
        std::fprintf(stderr, "Erreur à la libération : %s\n", hipGetErrorString(status2));
        return 1;
    }
    return 0;
}