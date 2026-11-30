#pragma once

#include <hip/hip_runtime.h>
#include <cstdlib>
#include <iostream>

#define HIP_CHECK(appel)                                              \
    do {                                                              \
        hipError_t err_ = (appel);                                    \
        if (err_ != hipSuccess) {                                     \
            std::cerr << "Erreur HIP : " << hipGetErrorString(err_)   \
                      << " (" << __FILE__ << ":" << __LINE__ <<")\n"; \
            std::exit(EXIT_FAILURE);                                  \
        }                                                             \
    } while(0)