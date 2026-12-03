#pragma once
#include <cstddef>

template <typename T>
class VectorView {
public:
    VectorView(T* data, std::size_t size) : data_(data), size_(size) {}

    __host__ __device__ std::size_t size() const { return size_; }

    __host__ __device__ T& operator[](std::size_t n) { return data_[n]; }
    __host__ __device__ const T& operator[](std::size_t n) const { return data_[n]; }

    __host__ __device__ T& operator()(std::size_t i) { return data_[i]; }
    __host__ __device__ const T& operator()(std::size_t i) const { return data_[i]; }

private:
    T* data_;
    std::size_t size_;
};