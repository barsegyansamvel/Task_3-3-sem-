#pragma once

#include "Exercise.h"

namespace miit::algebra {

/** @brief Обнуляет первый минимум по модулю в каждом столбце. */
class Task1 final : public Exercise {
public:
    /**
     * @brief Создаёт матрицу для первого задания.
     * @param rows Число строк.
     * @param columns Число столбцов.
     * @param generator Источник элементов матрицы.
     */
    Task1(const std::size_t rows, const std::size_t columns, const Generator& generator);
    /** @brief Обнуляет первый по строкам минимум по модулю в каждом столбце. */
    void solve() override;
};

}
