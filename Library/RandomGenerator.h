#pragma once

#include "Generator.h"

#include <random>

namespace miit::algebra {

/** @brief Генератор случайных целых чисел из включительного диапазона. */
class RandomGenerator final : public Generator {
public:
    /** @throws std::invalid_argument Если min больше max. */
    RandomGenerator(const int min, const int max);
    /** @brief Возвращает очередное случайное число. */
    int generate() const override;

private:
    mutable std::mt19937 engine_{std::random_device{}()};
    mutable std::uniform_int_distribution<int> distribution_{};
};

}
