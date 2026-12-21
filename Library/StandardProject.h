#pragma once
#include "Project.h"

namespace miit::construction {

/** @brief Готовый проект с фиксированной стоимостью. */
class StandardProject final : public Project {
public:
    using Project::Project;
    long long getPrice() const noexcept override;
};

}
