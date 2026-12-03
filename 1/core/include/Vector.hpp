#pragma once
#include "Data.hpp"
#include "VectorView.hpp"
#include "kernels.hpp" // <-- добавили
#include <memory>

template <typename T>
class Vector {
public:
    explicit Vector(std::size_t size)
        : data_(std::make_shared<Data<T>>(size)),
        view_(data_->data(), size) {
    }

    std::size_t size() const { return data_->size(); }

    Data<T>& data() { return *data_; }
    const Data<T>& data() const { return *data_; }

    VectorView<T>& view() { return view_; }
    const VectorView<T>& view() const { return view_; }

    // Перегрузка оператора +
    friend Vector operator+(const Vector& a, const Vector& b) {
        if (a.size() != b.size()) {
            throw std::invalid_argument("Vector sizes must match");
        }
        Vector result(a.size());
        launch_vecadd(a.view(), b.view(), result.view());
        return result;
    }

private:
    std::shared_ptr<Data<T>> data_;
    VectorView<T> view_;
};