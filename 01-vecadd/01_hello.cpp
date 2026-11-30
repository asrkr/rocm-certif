#include <cstdio>

#include <hip/hip_runtime.h>

#include "hip_check.hpp"

__global__ void hello() {
    unsigned int index = blockDim.x * blockIdx.x + threadIdx.x;
    printf("Hello from thread %u (%u, %u)\n", index, blockIdx.x, threadIdx.x);
}

int main() {
    hello<<<2, 4>>>();
    HIP_CHECK(hipDeviceSynchronize());
    return 0;
}