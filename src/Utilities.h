#ifndef UTILITIES_H
#define UTILITIES_H

#include <string>
#include <stdexcept>

static inline void cuda_check(cudaError_t e, const char* msg) {
    if (e != cudaSuccess) {
        throw std::runtime_error(
            std::string(msg) + ": " + cudaGetErrorString(e));
    }
}

#endif // UTILITIES_H
