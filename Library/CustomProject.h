#pragma once
#include "Project.h"

namespace miit::construction {

/** @brief Индивидуальный проект с процентной надбавкой. */
class CustomProject final : public Project {
public:
    CustomProject(const std::string& name, const int basePrice, const int markup);
    long long getPrice() const noexcept override;

private:
    const int markup_ = 0;
};

}
