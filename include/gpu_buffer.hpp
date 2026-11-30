#pragma once

#include <cstddef>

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

    // Prevents GpuBuffer copy
    GpuBuffer(const GpuBuffer&) = delete;
    GpuBuffer& operator=(const GpuBuffer&) = delete;

    float* data() { return data_; }
    std::size_t size() const { return n_; }
    std::size_t bytes() const { return n_ * sizeof(float); }

private:
    float* data_ = nullptr;
    std::size_t n_;
};