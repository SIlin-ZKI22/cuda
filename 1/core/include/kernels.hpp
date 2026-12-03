#pragma once
#include "VectorView.hpp"

template <typename T>
void launch_vecadd(const VectorView<T>& a, const VectorView<T>& b, const VectorView<T>& c);

// Новая функция для замера времени
template <typename T>
float launch_vecadd_timed(const VectorView<T>& a, const VectorView<T>& b, const VectorView<T>& c);