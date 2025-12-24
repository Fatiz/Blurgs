#ifndef UTILITIES_H
#define UTILITIES_H

#include <string>
#include <stdexcept>

#include <cuda_runtime.h>

struct EveryN
{
    unsigned N;
    unsigned remaining;

    explicit EveryN(unsigned N) : N(N), remaining(N) {};

    void reset()
    {
        remaining = N;
	}

    void tick()
    {
        if (remaining > 0)
        {
            --remaining;
        }
	}

    bool ready() const
    {
        return remaining == 0;
    }
};

static inline void cuda_check(cudaError_t e, const char* msg) {
    if (e != cudaSuccess) {
        throw std::runtime_error(
            std::string(msg) + ": " + cudaGetErrorString(e));
    }
}

#endif // UTILITIES_H
