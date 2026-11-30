#include <cstddef>
#include <iostream>
#include <vector>

#include <hip/hip_runtime.h>

#include "hip_check.hpp"

class GpuBuffer {
public:
    GpuBuffer(std::size_t n) : n_(n) {
        HIP_CHECK(hipMalloc(&data_, bytes()));
    }

    ~GpuBuffer() {
        (void)hipFree(data_);
    }
    
    GpuBuffer(const GpuBuffer&) = delete;
    GpuBuffer& operator=(const GpuBuffer&) = delete;

    float* data() { return data_; }
    std::size_t size() const { return n_; }
    std::size_t bytes() const { return n_ * sizeof(float); }

private:
    float* data_ = nullptr;
    std::size_t n_;
};

__global__ void vecadd(const float* a, const float* b, float* c, std::size_t n) {
    unsigned int index = blockDim.x * blockIdx.x + threadIdx.x;
    if (index < n) {
        c[index] = a[index] + b[index];
    }
}

int main() {
    constexpr std::size_t N = 1000;

    std::vector<float> h_a(N);
    for (std::size_t i = 0; i < N; i++) {
        h_a[i] = static_cast<float>(i);
    }
    std::vector<float> h_b(N);
    for (std::size_t i = 0; i < N; i++) {
        h_b[i] = static_cast<float>(2 * i);
    }
    std::vector<float> h_c(N);

    GpuBuffer d_a(N);
    GpuBuffer d_b(N);
    GpuBuffer d_c(N);

    HIP_CHECK(hipMemcpy(d_a.data(), h_a.data(), d_a.bytes(), hipMemcpyHostToDevice));
    HIP_CHECK(hipMemcpy(d_b.data(), h_b.data(), d_b.bytes(), hipMemcpyHostToDevice));

    constexpr int threads = 256;
    constexpr int nb_blocs = (N + threads - 1) / threads;

    vecadd<<<nb_blocs, threads>>>(d_a.data(), d_b.data(), d_c.data(), N);
    HIP_CHECK(hipGetLastError());
    HIP_CHECK(hipDeviceSynchronize());

    HIP_CHECK(hipMemcpy(h_c.data(), d_c.data(), d_c.bytes(), hipMemcpyDeviceToHost));

    int erreurs = 0;
    for (std::size_t i = 0; i < N; i++) {
        if (h_c[i] != h_a[i] + h_b[i]) {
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