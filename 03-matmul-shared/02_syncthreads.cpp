#include <cstdio>

#include <hip/hip_runtime.h>

#include "hip_check.hpp"

constexpr int TILE = 4;

__global__ void syncthreads_demo() {
    __shared__ float tuile[TILE][TILE];
    tuile[threadIdx.y][threadIdx.x] = static_cast<float>(10 * threadIdx.y + threadIdx.x);
    __syncthreads();
    float voisin = tuile[TILE-1-threadIdx.y][TILE-1-threadIdx.x];
    printf("thread (%u, %u) lit le miroir : %f\n", threadIdx.y, threadIdx.x, voisin);
}

int main() {
    dim3 bloc(TILE, TILE);
    syncthreads_demo<<<1, bloc>>>();
    HIP_CHECK(hipGetLastError());
    HIP_CHECK(hipDeviceSynchronize());
    return 0;
}