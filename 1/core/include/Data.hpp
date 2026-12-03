#pragma once
#include <cstddef>
#include <cuda_runtime.h>
#include <stdexcept>

template <typename T>
class Data {
public:
    explicit Data(std::size_t size) : size_(size) {
        cudaError_t err = cudaMalloc(&data_, size_ * sizeof(T));
        if (err != cudaSuccess) {
            throw std::runtime_error("Failed to allocate device memory");
        }
    }

    ~Data() {
        if (data_) {
            cudaFree(data_);
        }
    }

    // Запрещаем копирование, разрешаем перемещение (RAII)
    Data(const Data&) = delete;
    Data& operator=(const Data&) = delete;

    Data(Data&& other) noexcept : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
    }

    Data& operator=(Data&& other) noexcept {
        if (this != &other) {
            if (data_) cudaFree(data_);
            data_ = other.data_;
            size_ = other.size_;
            other.data_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    T* data() { return data_; }
    const T* data() const { return data_; }
    std::size_t size() const { return size_; }

    void copy_to_host(T* host_ptr) const {
        cudaMemcpy(host_ptr, data_, size_ * sizeof(T), cudaMemcpyDeviceToHost);
    }

    void copy_from_host(const T* host_ptr) {
        cudaMemcpy(data_, host_ptr, size_ * sizeof(T), cudaMemcpyHostToDevice);
    }

private:
    T* data_ = nullptr;
    std::size_t size_ = 0;
};