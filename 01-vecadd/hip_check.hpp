#pragma once

#include <cstdio>
#include <hip/hip_runtime.h>

struct HipCallFailed {};

#define HIP_CHECK(call)                                                      \
    do {                                                                     \
        const hipError_t hip_status = (call);                                \
        if (hip_status != hipSuccess) {                                      \
            std::fprintf(stderr, "%s:%d : %s : %s\n",                        \
                        __FILE__, __LINE__, #call,                           \
                        hipGetErrorString(hip_status));                      \
            throw HipCallFailed{};                                           \
        }                                                                    \
    } while (false)