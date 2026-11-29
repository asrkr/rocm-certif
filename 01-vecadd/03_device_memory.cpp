#include <cstdio>
#include <cstddef>
#include <hip/hip_runtime.h>

bool checkHipError(const hipError_t status, const char* operation) {
    if (status == hipSuccess) {
        return true;
    }
    std::fprintf(stderr, "%s : %s\n", operation, hipGetErrorString(status));
    return false;
}

int main() {
    constexpr std::size_t N = 4;
    int h_input[N] = {10, 20, 30, 40};
    int h_output[N] = {};
    int* d_values = nullptr;
    std::size_t bytes = N * sizeof(int);
    const hipError_t status_alloc = hipMalloc(&d_values, bytes);
    if (!checkHipError(status_alloc, "Allocation GPU")) {
        return 1;
    }
    const hipError_t status_copie = hipMemcpy(d_values, h_input, bytes, hipMemcpyHostToDevice);
    if (!checkHipError(status_copie, "Copie sur GPU")) {
        checkHipError(hipFree(d_values), "Désallocation GPU");
        return 1;
    }
    hipError_t status_retour = hipMemcpy(h_output, d_values, bytes, hipMemcpyDeviceToHost);
    if (!checkHipError(status_retour, "Retour CPU")) {
        checkHipError(hipFree(d_values), "Désallocation GPU");
        return 1;
    }
    hipError_t status_free = hipFree(d_values);
    if (!checkHipError(status_free, "Désallocation GPU")) {
        return 1;
    }
    std::printf("Tableau final : {");
    for (std::size_t i = 0; i < N; i++) {
        std::printf(" %d ", h_output[i]);
    }
    std::printf("}\n");
    return 0;
}