#pragma once

#include "Generator.h"

namespace miit::algebra {

class ConstantGenerator final : public Generator {
public:
    explicit ConstantGenerator(int value);
    int generate() override;

private:
    const int value_;
};

}
