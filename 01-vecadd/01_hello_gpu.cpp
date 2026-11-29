#include <cstdio>
#include <hip/hip_runtime.h>

__global__ void hello() {
    printf("Hello from GPU !\n");
}

int main() {
    hello<<<1, 1>>>();
    hipError_t status = hipDeviceSynchronize();
    if (status != hipSuccess) {
        std::fprintf(stderr, "Erreur HIP : %s\n", hipGetErrorString(status));
        return 1;
    }
    return 0;
}