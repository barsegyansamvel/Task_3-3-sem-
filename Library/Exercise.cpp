#include "Exercise.h"

namespace miit::algebra {

Exercise::Exercise(const std::size_t rows, const std::size_t columns,
                   const Generator& generator)
    : matrix_{rows, columns}, generator_{generator} {
    matrix_.fill(generator_);
}

Exercise::~Exercise() = default;

const Matrix<int>& Exercise::matrix() const noexcept { return matrix_; }

Matrix<int>& Exercise::matrix() noexcept { return matrix_; }

}
