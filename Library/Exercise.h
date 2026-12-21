#pragma once

#include "Generator.h"
#include "Matrix.h"

#include <cstddef>

namespace miit::algebra {

/** @brief Общая основа задач: владеет матрицей и использует переданный генератор. */
class Exercise {
public:
    /**
     * @brief Создаёт матрицу и заполняет её через генератор.
     * @param rows Число строк.
     * @param columns Число столбцов.
     * @param generator Источник значений; должен существовать всё время жизни Exercise.
     */
    Exercise(const std::size_t rows, const std::size_t columns,
             const Generator& generator);
    /** @brief Удаляет объект задачи через указатель на базовый класс. */
    virtual ~Exercise() = default;

    /**
     * @brief Запрещает копирование, поскольку задача хранит ссылку на генератор.
     * @param other Исходная задача.
     */
    Exercise(const Exercise& other) = delete;
    /**
     * @brief Запрещает копирующее присваивание.
     * @param other Исходная задача.
     */
    Exercise& operator=(const Exercise& other) = delete;

    /**
     * @brief Даёт доступ к матрице только для чтения.
     * @return Константная ссылка на матрицу.
     */
    const Matrix<int>& matrix() const noexcept;
    /**
     * @brief Даёт доступ к матрице для изменения.
     * @return Ссылка на матрицу.
     */
    Matrix<int>& matrix() noexcept;
    /** @brief Выполняет алгоритм конкретной задачи. */
    virtual void solve() = 0;

protected:
    /** @brief Матрица, которую изменяет конкретная задача. */
    Matrix<int> matrix_{};
    /** @brief Источник значений, переданный при создании задачи. */
    const Generator& generator_;
};

}
