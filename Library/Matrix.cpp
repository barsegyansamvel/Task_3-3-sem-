#define MIIT_MATRIX_IMPLEMENTATION
#include "Matrix.h"

#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace miit::algebra {

template <typename T>
Matrix<T>::Matrix() = default;

template <typename T>
Matrix<T>::Matrix(const std::size_t rows, const std::size_t columns)
    : Matrix{rows, columns, T{}} {}

template <typename T>
Matrix<T>::Matrix(const std::size_t rows, const std::size_t columns, const T& value)
    : rows_{rows}, columns_{columns} {
    if (columns != 0 && rows > std::numeric_limits<std::size_t>::max() / columns) {
        throw std::length_error("Matrix dimensions are too large");
    }
    data_.assign(rows * columns, value);
}

template <typename T>
Matrix<T>::Matrix(const Matrix& other)
    : rows_{other.rows_}, columns_{other.columns_}, data_{other.data_} {}

template <typename T>
Matrix<T>::Matrix(Matrix&& other) noexcept
    : rows_{std::exchange(other.rows_, 0)},
      columns_{std::exchange(other.columns_, 0)},
      data_{std::move(other.data_)} {}

template <typename T>
Matrix<T>::~Matrix() = default;

template <typename T>
Matrix<T>& Matrix<T>::operator=(const Matrix& other) {
    if (this != &other) {
        Matrix copy{other};
        *this = std::move(copy);
    }
    return *this;
}

template <typename T>
Matrix<T>& Matrix<T>::operator=(Matrix&& other) noexcept {
    if (this != &other) {
        rows_ = std::exchange(other.rows_, 0);
        columns_ = std::exchange(other.columns_, 0);
        data_ = std::move(other.data_);
    }
    return *this;
}

template <typename T>
Matrix<T>& Matrix<T>::operator<<(const std::vector<T>& row) {
    const std::size_t new_columns = rows_ == 0 && columns_ == 0 ? row.size() : columns_;
    if (row.size() != new_columns) {
        throw std::invalid_argument("Row width does not match matrix width");
    }
    if (rows_ == std::numeric_limits<std::size_t>::max()) {
        throw std::length_error("Too many matrix rows");
    }
    data_.insert(data_.end(), row.begin(), row.end());
    columns_ = new_columns;
    ++rows_;
    return *this;
}

template <typename T>
Matrix<T>& Matrix<T>::operator>>(std::vector<T>& row) {
    if (rows_ == 0) {
        throw std::out_of_range("Matrix has no rows");
    }
    std::vector<T> removed{data_.end() - columns_, data_.end()};
    row = std::move(removed);
    data_.resize(data_.size() - columns_);
    --rows_;
    return *this;
}

template <typename T>
T& Matrix<T>::operator[](const std::size_t index) {
    return data_.at(index);
}

template <typename T>
const T& Matrix<T>::operator[](const std::size_t index) const {
    return data_.at(index);
}

template <typename T>
T& Matrix<T>::operator()(const std::size_t row, const std::size_t column) {
    if (row >= rows_ || column >= columns_) {
        throw std::out_of_range("Matrix index is out of range");
    }
    return data_[row * columns_ + column];
}

template <typename T>
const T& Matrix<T>::operator()(const std::size_t row, const std::size_t column) const {
    if (row >= rows_ || column >= columns_) {
        throw std::out_of_range("Matrix index is out of range");
    }
    return data_[row * columns_ + column];
}

template <typename T>
std::size_t Matrix<T>::rows() const noexcept { return rows_; }

template <typename T>
std::size_t Matrix<T>::columns() const noexcept { return columns_; }

template <typename T>
std::size_t Matrix<T>::size() const noexcept { return data_.size(); }

template <typename T>
void Matrix<T>::fill(const Generator& generator) {
    for (T& element : data_) {
        element = static_cast<T>(generator.generate());
    }
}

template <typename T>
std::string Matrix<T>::toString() const {
    std::string result{};
    for (std::size_t row = 0; row < rows_; ++row) {
        for (std::size_t column = 0; column < columns_; ++column) {
            if (column != 0) {
                result += ' ';
            }
            if constexpr (std::is_same_v<T, std::string>) {
                result += (*this)(row, column);
            } else {
                using std::to_string;
                result += to_string((*this)(row, column));
            }
        }
        if (row + 1 < rows_) {
            result += '\n';
        }
    }
    return result;
}

}
