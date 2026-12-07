#include "Task2.h"

#include <cstddef>
#include <utility>

namespace miit::algebra {

Task2::Task2(const std::size_t rows, const std::size_t columns,
             const Generator& generator)
    : Exercise{rows, columns, generator} {}

void Task2::solve() {
    if (matrix_.rows() == 0) {
        return;
    }
    std::size_t kept_columns = 0;
    for (std::size_t column = 0; column < matrix_.columns(); ++column) {
        if (matrix_(0, column) <= matrix_(matrix_.rows() - 1, column)) {
            ++kept_columns;
        }
    }

    Matrix<int> result{matrix_.rows(), kept_columns};
    std::size_t destination = 0;
    for (std::size_t column = 0; column < matrix_.columns(); ++column) {
        if (matrix_(0, column) <= matrix_(matrix_.rows() - 1, column)) {
            for (std::size_t row = 0; row < matrix_.rows(); ++row) {
                result(row, destination) = matrix_(row, column);
            }
            ++destination;
        }
    }
    matrix_ = std::move(result);
}

}
