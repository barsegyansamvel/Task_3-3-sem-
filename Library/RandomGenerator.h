#pragma once

#include "Generator.h"

#include <random>

namespace miit::algebra {

/** @brief Генератор случайных целых чисел из включительного диапазона. */
class RandomGenerator final : public Generator {
public:
    /**
     * @brief Создаёт генератор с включительными границами диапазона.
     * @param min Наименьшее возможное число.
     * @param max Наибольшее возможное число.
     * @throws std::invalid_argument Если min больше max.
     */
    RandomGenerator(const int min, const int max);
    /**
     * @brief Выдаёт очередное случайное число.
     * @return Число от min до max включительно.
     */
    int generate() const override;

private:
    mutable std::mt19937 engine_{std::random_device{}()};
    mutable std::uniform_int_distribution<int> distribution_{};
};

}
