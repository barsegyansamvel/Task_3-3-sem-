#pragma once

#include "Generator.h"

#include <cstddef>
#include <string>
#include <vector>

namespace miit::algebra {

/**
 * @brief Прямоугольная двумерная коллекция с хранением элементов по строкам.
 * @tparam T Тип элемента матрицы.
 */
template <typename T>
class Matrix {
public:
    /** @brief Создаёт пустую матрицу размером 0 x 0. */
    Matrix();
    /**
     * @brief Создаёт матрицу заданного размера с элементами T{}.
     * @param rows Число строк.
     * @param columns Число столбцов.
     * @throws std::length_error Если произведение размеров не помещается в std::size_t.
     */
    Matrix(const std::size_t rows, const std::size_t columns);
    /**
     * @brief Создаёт матрицу заданного размера и заполняет её значением.
     * @param rows Число строк.
     * @param columns Число столбцов.
     * @param value Значение каждого элемента.
     * @throws std::length_error Если произведение размеров не помещается в std::size_t.
     */
    Matrix(const std::size_t rows, const std::size_t columns, const T& value);
    /**
     * @brief Создаёт независимую копию матрицы.
     * @param other Исходная матрица.
     */
    Matrix(const Matrix& other);
    /**
     * @brief Переносит содержимое и оставляет исходную матрицу пустой.
     * @param other Исходная матрица.
     */
    Matrix(Matrix&& other) noexcept;
    /** @brief Освобождает ресурсы матрицы. */
    ~Matrix();

    /**
     * @brief Копирующее присваивание.
     * @param other Исходная матрица.
     * @return Текущая матрица.
     */
    Matrix& operator=(const Matrix& other);
    /**
     * @brief Перемещающее присваивание.
     * @param other Исходная матрица.
     * @return Текущая матрица.
     */
    Matrix& operator=(Matrix&& other) noexcept;
    /**
     * @brief Добавляет строку в конец матрицы.
     * @param row Добавляемая строка; в пустой матрице её длина задаёт число столбцов.
     * @return Текущая матрица.
     * @throws std::invalid_argument Если длина строки не совпадает с числом столбцов.
     * @throws std::length_error Если число строк уже максимально допустимое.
     */
    Matrix& operator<<(const std::vector<T>& row);
    /**
     * @brief Удаляет последнюю строку матрицы и записывает её в row.
     * @param row Получатель удалённой строки.
     * @return Текущая матрица.
     * @throws std::out_of_range Если в матрице нет строк.
     */
    Matrix& operator>>(std::vector<T>& row);

    /**
     * @brief Доступ к элементу по линейному индексу.
     * @param index Индекс в порядке строк.
     * @return Изменяемый элемент.
     * @throws std::out_of_range Если индекс вне матрицы.
     */
    T& operator[](const std::size_t index);
    /**
     * @brief Доступ к элементу по линейному индексу без изменения.
     * @param index Индекс в порядке строк.
     * @return Элемент только для чтения.
     * @throws std::out_of_range Если индекс вне матрицы.
     */
    const T& operator[](const std::size_t index) const;
    /**
     * @brief Доступ к элементу по координатам.
     * @param row Номер строки с нуля.
     * @param column Номер столбца с нуля.
     * @return Изменяемый элемент.
     * @throws std::out_of_range Если координаты вне матрицы.
     */
    T& operator()(const std::size_t row, const std::size_t column);
    /**
     * @brief Доступ к элементу по координатам без изменения.
     * @param row Номер строки с нуля.
     * @param column Номер столбца с нуля.
     * @return Элемент только для чтения.
     * @throws std::out_of_range Если координаты вне матрицы.
     */
    const T& operator()(const std::size_t row, const std::size_t column) const;

    /**
     * @brief Узнаёт число строк.
     * @return Число строк.
     */
    std::size_t rows() const noexcept;
    /**
     * @brief Узнаёт число столбцов.
     * @return Число столбцов.
     */
    std::size_t columns() const noexcept;
    /**
     * @brief Узнаёт общее число элементов.
     * @return Число элементов.
     */
    std::size_t size() const noexcept;

    /**
     * @brief Заполняет каждый элемент следующим числом генератора.
     * @param generator Источник значений.
     */
    void fill(const Generator& generator);

    /**
     * @brief Представляет матрицу текстом.
     * @return Элементы через пробел, строки через перевод строки.
     */
    std::string toString() const;

private:
    std::size_t rows_ = 0;
    std::size_t columns_ = 0;
    std::vector<std::vector<T>> data_{};
};

}

#ifndef MIIT_MATRIX_IMPLEMENTATION
#include "Matrix.cpp"
#endif
