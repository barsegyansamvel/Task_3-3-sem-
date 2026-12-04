#pragma once

#include "Generator.h"

namespace miit::algebra {

/** @brief При каждом вызове возвращает одно заданное число. */
class ConstantGenerator final : public Generator {
public:
    /** @brief Сохраняет значение для заполнения матрицы. */
    explicit ConstantGenerator(const int value);
    /** @brief Возвращает сохранённое значение. */
    int generate() const override;

private:
    const int value_;
};

}
