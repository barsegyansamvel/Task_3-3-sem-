#pragma once

#include "Generator.h"

#include <random>

namespace miit::algebra {

class RandomGenerator final : public Generator {
public:
    RandomGenerator(int min, int max);
    int generate() override;

private:
    std::mt19937 engine_{std::random_device{}()};
    std::uniform_int_distribution<int> distribution_{};
};

}
