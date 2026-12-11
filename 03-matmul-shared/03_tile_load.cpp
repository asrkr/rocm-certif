#include <cstddef>
#include <iostream>
#include <vector>

#include <hip/hip_runtime.h>

#include "gpu_buffer.hpp"
#include "hip_check.hpp"

constexpr int TILE = 4;

__global__ void load_tile(const float* a, float* out, std::size_t k, std::size_t t) {
    __shared__ float tuile_a[TILE][TILE];

    unsigned int row = threadIdx.y;

    tuile_a[threadIdx.y][threadIdx.x] = a[row * k + (t * TILE + threadIdx.x)];

    __syncthreads();

    out[threadIdx.y * TILE + threadIdx.x] = tuile_a[threadIdx.y][threadIdx.x];
}

int main() {
    constexpr std::size_t M = 4;
    constexpr std::size_t K = 8;
    constexpr std::size_t t = 1;

    std::vector<float> h_a(M * K);
    for (std::size_t i = 0; i < M; i++) {
        for (std::size_t j = 0; j < K; j++) {
            h_a[i * K + j] = static_cast<float>(10 * i + j);
        }
    }

    std::vector<float> h_out(TILE * TILE);

    GpuBuffer d_a(M * K);
    GpuBuffer d_out(TILE * TILE);

    HIP_CHECK(hipMemcpy(d_a.data(), h_a.data(), d_a.bytes(), hipMemcpyHostToDevice));

    dim3 threads(TILE, TILE);

    load_tile<<<1, threads>>>(d_a.data(), d_out.data(), K, t);
    HIP_CHECK(hipGetLastError());
    HIP_CHECK(hipDeviceSynchronize());

    HIP_CHECK(hipMemcpy(h_out.data(), d_out.data(), d_out.bytes(), hipMemcpyDeviceToHost));

    for (int i = 0; i < TILE; i++) {
        for (int j = 0; j < TILE; j++) {
            std::cout << h_out[i * TILE + j] << " ";
        }
        std::cout << "\n";
    }

    return 0;
}