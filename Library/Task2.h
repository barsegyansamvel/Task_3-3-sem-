#pragma once

#include "Exercise.h"

namespace miit::algebra {

/** @brief Удаляет столбцы, где первый элемент больше последнего. */
class Task2 final : public Exercise {
public:
    /**
     * @brief Создаёт матрицу для второго задания.
     * @param rows Число строк.
     * @param columns Число столбцов.
     * @param generator Источник элементов матрицы.
     */
    Task2(const std::size_t rows, const std::size_t columns, const Generator& generator);
    /** @brief Удаляет столбцы, у которых первый элемент больше последнего. */
    void solve() override;
};

}
