#include <vector>
#include <iostream>
#include <cstddef>
#include <hip/hip_runtime.h>

int main() {
    constexpr std::size_t N = 1024;
    std::vector<float> h_src(1024);
    for (std::size_t i = 0; i < N; i++) {
        h_src[i] = i * 0.5f;
    }
    std::vector<float> h_dst(N);

    float* d_buf = nullptr;
    std::size_t bytes = sizeof(float) * N;
    hipMalloc(&d_buf, bytes);

    hipMemcpy(d_buf, h_src.data(), bytes, hipMemcpyHostToDevice);
    hipMemcpy(h_dst.data(), d_buf, bytes, hipMemcpyDeviceToHost);

    hipFree(d_buf);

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