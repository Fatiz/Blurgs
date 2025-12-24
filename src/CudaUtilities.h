#ifndef CUDA_UTILITIES_H
#define CUDA_UTILITIES_H

#include <cuda_runtime.h>

#include <string>
#include <stdexcept>

static inline void cuda_check(cudaError_t e, const char* msg)
{
	if (e != cudaSuccess)
	{
		throw std::runtime_error(
			std::string(msg) + ": " + cudaGetErrorString(e));
	}
}

#endif // CUDA_UTILITIES_H
