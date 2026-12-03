#include "kernels.hpp"
#include <cuda_runtime.h>
#include <stdexcept>

template <typename T>
__global__ void kernel_vecadd(VectorView<T> a, VectorView<T> b, VectorView<T> c) {
    std::size_t i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < a.size()) {
        c[i] = a[i] + b[i];
    }
}

template <typename T>
void launch_vecadd(const VectorView<T>& a, const VectorView<T>& b, const VectorView<T>& c) {
    int threadsPerBlock = 256;
    int blocksPerGrid = (a.size() + threadsPerBlock - 1) / threadsPerBlock;
    kernel_vecadd<float> << <blocksPerGrid, threadsPerBlock >> > (a, b, c);
}

// Реализация замера с помощью CUDA Events
template <typename T>
float launch_vecadd_timed(const VectorView<T>& a, const VectorView<T>& b, const VectorView<T>& c) {
    int threadsPerBlock = 256;
    int blocksPerGrid = (a.size() + threadsPerBlock - 1) / threadsPerBlock;

    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);

    cudaEventRecord(start);
    kernel_vecadd<float> << <blocksPerGrid, threadsPerBlock >> > (a, b, c);
    cudaEventRecord(stop);

    cudaEventSynchronize(stop);
    float milliseconds = 0;
    cudaEventElapsedTime(&milliseconds, start, stop);

    cudaEventDestroy(start);
    cudaEventDestroy(stop);

    return milliseconds;
}

template void launch_vecadd<float>(const VectorView<float>&, const VectorView<float>&, const VectorView<float>&);
template float launch_vecadd_timed<float>(const VectorView<float>&, const VectorView<float>&, const VectorView<float>&);