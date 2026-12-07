#include "RandomGenerator.h"

#include <stdexcept>

namespace miit::algebra {

RandomGenerator::RandomGenerator(const int min, const int max) {
    if (min > max) {
        throw std::invalid_argument("Minimum exceeds maximum");
    }
    distribution_ = std::uniform_int_distribution<int>{min, max};
}

int RandomGenerator::generate() const {
    return distribution_(engine_);
}

}
