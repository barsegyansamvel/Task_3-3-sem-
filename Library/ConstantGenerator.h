#pragma once

#include "Generator.h"

namespace miit::algebra {

/** @brief При каждом вызове возвращает одно заданное число. */
class ConstantGenerator final : public Generator {
public:
    /**
     * @brief Сохраняет значение для заполнения матрицы.
     * @param value Возвращаемое число.
     */
    explicit ConstantGenerator(const int value);
    /**
     * @brief Выдаёт сохранённое число.
     * @return Значение, переданное конструктору.
     */
    int generate() const override;

private:
    const int value_;
};

}
