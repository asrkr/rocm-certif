#include <cstdio>

#include <hip/hip_runtime.h>

#include "hip_check.hpp"

__global__ void hello2d() {
    unsigned int col = blockIdx.x * blockDim.x + threadIdx.x;
    unsigned int row = blockIdx.y * blockDim.y + threadIdx.y;
    unsigned int index = row * gridDim.x * blockDim.x + col;
    printf("Hello from thread %u (row: %u, col: %u)\n", index, row, col);
}

int main() {
    dim3 threads(2, 2);
    dim3 blocs(2, 2);
    hello2d<<<blocs, threads>>>();
    HIP_CHECK(hipGetLastError());
    HIP_CHECK(hipDeviceSynchronize());
    return 0;
}