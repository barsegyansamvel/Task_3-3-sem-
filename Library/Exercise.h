#pragma once

#include "Generator.h"
#include "Matrix.h"

#include <cstddef>

namespace miit::algebra {

/** @brief Общая основа задач: владеет матрицей и использует переданный генератор. */
class Exercise {
public:
    /** @brief Создаёт матрицу и заполняет её через генератор. */
    Exercise(const std::size_t rows, const std::size_t columns,
             const Generator& generator);
    virtual ~Exercise();

    Exercise(const Exercise&) = delete;
    Exercise& operator=(const Exercise&) = delete;

    /** @brief Возвращает матрицу только для чтения. */
    const Matrix<int>& matrix() const noexcept;
    /** @brief Возвращает матрицу для изменения. */
    Matrix<int>& matrix() noexcept;
    /** @brief Выполняет алгоритм конкретной задачи. */
    virtual void solve() = 0;

protected:
    Matrix<int> matrix_{};
    const Generator& generator_;
};

}
