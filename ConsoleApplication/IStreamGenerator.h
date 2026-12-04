#pragma once

#include "Generator.h"

#include <iostream>

namespace miit::algebra {

class IStreamGenerator final : public Generator {
public:
    explicit IStreamGenerator(std::istream& in = std::cin);
    int generate() override;

private:
    std::istream& in_;
};

}
