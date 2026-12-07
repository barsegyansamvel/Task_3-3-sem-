#include "IStreamGenerator.h"

#include <istream>
#include <stdexcept>

namespace miit::algebra {

IStreamGenerator::IStreamGenerator(std::istream& in) : in_{in} {}

int IStreamGenerator::generate() const {
    int value = 0;
    if (!(in_ >> value)) {
        throw std::runtime_error("Failed to read a matrix element");
    }
    return value;
}

}
