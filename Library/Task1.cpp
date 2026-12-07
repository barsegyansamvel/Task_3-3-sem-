#include "Task1.h"

#include <cstddef>
#include <cstdlib>

namespace miit::algebra {

Task1::Task1(const std::size_t rows, const std::size_t columns,
             const Generator& generator)
    : Exercise{rows, columns, generator} {}

void Task1::solve() {
    for (std::size_t column = 0; column < matrix_.columns(); ++column) {
        if (matrix_.rows() == 0) {
            break;
        }
        std::size_t min_row = 0;
        long long min_abs = std::llabs(static_cast<long long>(matrix_(0, column)));
        for (std::size_t row = 1; row < matrix_.rows(); ++row) {
            const long long current_abs =
                std::llabs(static_cast<long long>(matrix_(row, column)));
            if (current_abs < min_abs) {
                min_abs = current_abs;
                min_row = row;
            }
        }
        matrix_(min_row, column) = 0;
    }
}

}
