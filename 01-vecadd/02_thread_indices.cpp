#include <cstdio>
#include <hip/amd_detail/amd_hip_runtime.h>
#include <hip/hip_runtime.h>

__global__ void hello() {
    printf("Hello from thread %u, block %u\n", threadIdx.x, blockIdx.x);
}

int main() {
    hello<<<2, 3>>>();
    hipError_t status = hipDeviceSynchronize();
    if (status != hipSuccess) {
        std::fprintf(stderr, "Erreur HIP : %s\n", hipGetErrorString(status));
        return 1;
    }
    return 0;
}