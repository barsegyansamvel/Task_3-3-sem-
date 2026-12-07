#pragma once

#include "Generator.h"

#include <iostream>

namespace miit::algebra {

/** @brief Читает целые числа из переданного потока ввода. */
class IStreamGenerator final : public Generator {
public:
    /**
     * @brief Привязывает генератор к потоку ввода.
     * @param in Поток; по умолчанию std::cin.
     */
    explicit IStreamGenerator(std::istream& in = std::cin);
    /**
     * @brief Читает очередное целое число из потока.
     * @return Прочитанное число.
     * @throws std::runtime_error Если число не удалось прочитать.
     */
    int generate() const override;

private:
    std::istream& in_;
};

}
