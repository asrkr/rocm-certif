#include <cstdio>

#include <hip/hip_runtime.h>

#include "hip_check.hpp"

constexpr int TILE = 4;

__global__ void shared_demo() {
    __shared__ float tuile[TILE][TILE];
    tuile[threadIdx.y][threadIdx.x] = static_cast<float>(10 * threadIdx.y + threadIdx.x);
    printf("thread (%u, %u) : tuile = %f\n", threadIdx.y, threadIdx.x, tuile[threadIdx.y][threadIdx.x]);
}

int main() {
    dim3 bloc(TILE, TILE);
    shared_demo<<<1, bloc>>>();
    HIP_CHECK(hipGetLastError());
    HIP_CHECK(hipDeviceSynchronize());
    return 0;
}