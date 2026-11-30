#include <cstddef>
#include <iostream>
#include <vector>

#include <hip/hip_runtime.h>

#include "hip_check.hpp"

__global__ void vecadd(const float* a, const float* b, float* c, std::size_t n) {
    unsigned int index = blockDim.x * blockIdx.x + threadIdx.x;
    if (index < n) {
        c[index] = a[index] + b[index];
    }
}

int main() {
    constexpr std::size_t N = 1000;
    constexpr std::size_t bytes = sizeof(float) * N;

    std::vector<float> h_a(N);
    for (std::size_t i = 0; i < N; i++) {
        h_a[i] = static_cast<float>(i);
    }
    std::vector<float> h_b(N);
    for (std::size_t i = 0; i < N; i++) {
        h_b[i] = static_cast<float>(2 * i);
    }
    std::vector<float> h_c(N);

    float* d_a = nullptr;
    HIP_CHECK(hipMalloc(&d_a, bytes));
    float* d_b = nullptr;
    HIP_CHECK(hipMalloc(&d_b, bytes));
    float* d_c = nullptr;
    HIP_CHECK(hipMalloc(&d_c, bytes));

    HIP_CHECK(hipMemcpy(d_a, h_a.data(), bytes, hipMemcpyHostToDevice));
    HIP_CHECK(hipMemcpy(d_b, h_b.data(), bytes, hipMemcpyHostToDevice));

    constexpr int threads = 256;
    constexpr int nb_blocs = (N + threads - 1) / threads;

    vecadd<<<nb_blocs, threads>>>(d_a, d_b, d_c, N);
    HIP_CHECK(hipGetLastError());
    HIP_CHECK(hipDeviceSynchronize());

    HIP_CHECK(hipMemcpy(h_c.data(), d_c, bytes, hipMemcpyDeviceToHost));

    int erreurs = 0;
    for (std::size_t i = 0; i < N; i++) {
        if (h_c[i] != h_a[i] + h_b[i]) {
            erreurs++;
        }
    }
    if (erreurs != 0) {
        std::cout << erreurs << " erreurs détectées.\n";
    } else {
        std::cout << "Aucune erreur détectée !\n";
    }

    HIP_CHECK(hipFree(d_a));
    HIP_CHECK(hipFree(d_b));
    HIP_CHECK(hipFree(d_c));

    return 0;
}