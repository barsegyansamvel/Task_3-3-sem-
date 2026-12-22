#pragma once
#include "Project.h"

namespace miit::construction {

/** @brief Готовый проект с фиксированной стоимостью. */
class StandardProject final : public Project {
public:
    /** @brief Наследует конструктор Project с параметрами названия и базовой стоимости. */
    using Project::Project;
    /**
     * @brief Переводит фиксированную стоимость из рублей в копейки.
     * @return Стоимость готового проекта в копейках.
     */
    long long getPrice() const noexcept override;
};

}
