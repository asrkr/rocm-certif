#include <cstddef>
#include <vector>
#include <iostream>

#include <hip/hip_runtime.h>

#include "hip_check.hpp"

int main() {
    constexpr std::size_t N = 1024;
    std::vector<float> h_src(1024);
    for (std::size_t i = 0; i < N; i++) {
        h_src[i] = i * 0.5f;
    }
    std::vector<float> h_dst(N);

    float* d_buf = nullptr;
    std::size_t bytes = sizeof(float) * N;
    HIP_CHECK(hipMalloc(&d_buf, bytes));

    HIP_CHECK(hipMemcpy(d_buf, h_src.data(), bytes, hipMemcpyHostToDevice));
    HIP_CHECK(hipMemcpy(h_dst.data(), d_buf, bytes, hipMemcpyDeviceToHost));

    HIP_CHECK(hipFree(d_buf));

    int erreurs = 0;
    for (std::size_t i = 0; i < N; i++) {
        if (h_src[i] != h_dst[i]) {
            erreurs++;
        }
    }
    if (erreurs > 0) {
        std::cout << erreurs << " erreurs détectées.\n";
        return 1;
    } else {
        std::cout << "Aucune erreur détectée !\n";
        return 0;
    }
}