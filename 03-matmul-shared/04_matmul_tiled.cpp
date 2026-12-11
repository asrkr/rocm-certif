#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

#include <hip/hip_runtime.h>

#include "gpu_buffer.hpp"
#include "hip_check.hpp"


constexpr int TILE = 16;

__global__ void matmul_tiled(const float* a, const float* b, float* c, std::size_t m, std::size_t k, std::size_t n) {
    __shared__ float tuile_a[TILE][TILE];
    __shared__ float tuile_b[TILE][TILE];

    unsigned int col = blockIdx.x * blockDim.x + threadIdx.x;
    unsigned int row = blockIdx.y * blockDim.y + threadIdx.y;

    float s = 0.0f;
    for (std::size_t t = 0; t < k / TILE; t++) {
        tuile_a[threadIdx.y][threadIdx.x] = a[row * k + (t * TILE + threadIdx.x)];
        tuile_b[threadIdx.y][threadIdx.x] = b[(t * TILE + threadIdx.y) * n + col];
        __syncthreads();

        for (int q = 0; q < TILE; q++) {
            s += tuile_a[threadIdx.y][q] * tuile_b[q][threadIdx.x];
        }
        __syncthreads();
    }

    if (row < m && col < n) {
        c[row * n + col] = s;
    }
}

void matmul_cpu(const std::vector<float>& a, const std::vector<float>& b, std::vector<float>& c, std::size_t m, std::size_t k, std::size_t n) {
    for (std::size_t i = 0; i < m; i++) {
        for (std::size_t j = 0; j < n; j++) {
            float s = 0.0f;
            for (std::size_t p = 0; p < k; p++) {
                s += a[i * k + p] * b[p * n + j];
            }
            c[i * n + j] = s;
        }
    }
}


int main() {
    constexpr std::size_t M = 128;
    constexpr std::size_t K = 64;
    constexpr std::size_t N = 96;

    // 1. Données côté CPU
    std::vector<float> h_a(M * K);
    for (std::size_t i = 0; i < h_a.size(); i++) {
        h_a[i] = static_cast<float>(i % 7) * 0.1f;
    }
    std::vector<float> h_b(K * N);
    for (std::size_t i = 0; i < h_b.size(); i++) {
        h_b[i] = static_cast<float>(i % 5) * 0.1f;
    }
    std::vector<float> h_c(M * N);
    std::vector<float> h_ref(M * N);

    // Buffers GPU et copies vers le GPU
    GpuBuffer d_a(M * K);
    GpuBuffer d_b(K * N);
    GpuBuffer d_c(M * N);

    HIP_CHECK(hipMemcpy(d_a.data(), h_a.data(), d_a.bytes(), hipMemcpyHostToDevice));
    HIP_CHECK(hipMemcpy(d_b.data(), h_b.data(), d_b.bytes(), hipMemcpyHostToDevice));

    // Lancement du kernel
    dim3 threads(TILE, TILE);
    unsigned int blocs_x = (N + threads.x - 1) / threads.x;
    unsigned int blocs_y = (M + threads.y - 1) / threads.y;
    dim3 blocs(blocs_x, blocs_y);

    matmul_tiled<<<blocs, threads>>>(d_a.data(), d_b.data(), d_c.data(), M, K, N);
    HIP_CHECK(hipGetLastError());
    HIP_CHECK(hipDeviceSynchronize());

    // Récupération du résultat
    HIP_CHECK(hipMemcpy(h_c.data(), d_c.data(), d_c.bytes(), hipMemcpyDeviceToHost));

    // Référence CPU et comparaison
    matmul_cpu(h_a, h_b, h_ref, M, K, N);

    int erreurs = 0;
    for (std::size_t i = 0; i < h_c.size(); i++) {
        if (std::fabs(h_c[i] - h_ref[i]) > 1e-3f) {
            erreurs++;
        }
    }

    if (erreurs > 0) {
        std::cout << erreurs << " erreurs détectées.\n";
        return 1;
    } else {
        std::cout << "Aucune erreur détectée.\n";
        return 0;
    }
}