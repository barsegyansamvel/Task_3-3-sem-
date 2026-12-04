#pragma once

#include "Generator.h"

#include <cstddef>
#include <string>
#include <vector>

namespace miit::algebra {

template <typename T>
class Matrix {
public:
    
    Matrix();
    
    Matrix(const std::size_t rows, const std::size_t columns, const T& value = T{});
    
    Matrix(const Matrix& other);
    
    Matrix(Matrix&& other) noexcept;
    ~Matrix();

    Matrix& operator=(const Matrix& other);
    Matrix& operator=(Matrix&& other) noexcept;
    
    Matrix& operator<<(const std::vector<T>& row);
    
    Matrix& operator>>(std::vector<T>& row);

    
    T& operator[](const std::size_t index);
    const T& operator[](const std::size_t index) const;
    
    T& operator()(const std::size_t row, const std::size_t column);
    const T& operator()(const std::size_t row, const std::size_t column) const;

    std::size_t rows() const noexcept;
    std::size_t columns() const noexcept;
    std::size_t size() const noexcept;
    
    void fill(const Generator& generator);
    
    std::string toString() const;

private:
    std::size_t rows_ = 0;
    std::size_t columns_ = 0;
    std::vector<T> data_{};
};

}

#ifndef MIIT_MATRIX_IMPLEMENTATION
#include "Matrix.cpp"
#endif
