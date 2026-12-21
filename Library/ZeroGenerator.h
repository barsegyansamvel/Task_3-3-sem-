#pragma once

#include "Generator.h"

namespace miit::algebra {

/** @brief Генератор для заполнения матрицы нулями. */
class ZeroGenerator final : public Generator {
public:
    /**
     * @brief Выдаёт ноль.
     * @return 0.
     */
    int generate() const override;
};

}
