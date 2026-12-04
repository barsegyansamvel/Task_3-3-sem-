#pragma once

#include "Generator.h"
#include "Matrix.h"

#include <cstddef>

namespace miit::algebra {

class Exercise {
public:
    Exercise(std::size_t rows, std::size_t columns, Generator& generator);
    virtual ~Exercise();

    Exercise(const Exercise&) = delete;
    Exercise& operator=(const Exercise&) = delete;

    const Matrix<int>& matrix() const noexcept;
    Matrix<int>& matrix() noexcept;
    virtual void solve() = 0;

protected:
    Matrix<int> matrix_{};
    Generator& generator_;
};

}
