#include <cstddef>
#include <cstdio>
#include <hip/hip_runtime.h>

#include "hip_check.hpp"

__global__ void vecadd(const int* a, const int* b, int* c) {
    int indice = threadIdx.x;
    c[indice] = a[indice] + b[indice];
}

int main() {
    constexpr std::size_t N = 4;
    int h_a[N] = {1, 2, 3, 4};
    int h_b[N] = {10, 20, 30, 40};
    int h_c[N] = {};
    std::size_t bytes = sizeof(int) * N;

    int *d_a, *d_b, *d_c;
    HIP_CHECK(hipMalloc(&d_a, bytes));
    HIP_CHECK(hipMalloc(&d_b, bytes));
    HIP_CHECK(hipMalloc(&d_c, bytes));

    HIP_CHECK(hipMemcpy(d_a, h_a, bytes, hipMemcpyHostToDevice));
    HIP_CHECK(hipMemcpy(d_b, h_b, bytes, hipMemcpyHostToDevice));

    vecadd<<<1, N>>>(d_a, d_b, d_c);
    HIP_CHECK(hipDeviceSynchronize());
    HIP_CHECK(hipMemcpy(h_c, d_c, bytes, hipMemcpyDeviceToHost));

    HIP_CHECK(hipFree(d_a));
    HIP_CHECK(hipFree(d_b));
    HIP_CHECK(hipFree(d_c));
    
    int erreurs = 0;
    for (std::size_t i = 0; i < N; i++) {
        if (h_c[i] != h_a[i] + h_b[i]) {
            erreurs++;
        }
    }
    if (erreurs == 0) {
        printf("Aucune erreur sur les sommes.\n");
    } else {
        printf("%d erreurs détectées.\n", erreurs);
    }

    std::printf("Tableau final : {");
    for (std::size_t i = 0; i < N; i++) {
        printf(" %d ", h_c[i]);
    }
    std::printf("}\n");
    
    return erreurs == 0 ? 0 : 1;
}