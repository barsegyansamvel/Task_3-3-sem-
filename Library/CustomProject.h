#pragma once
#include "Project.h"

namespace miit::construction {

/** @brief Индивидуальный проект с процентной надбавкой. */
class CustomProject final : public Project {
public:
    /**
     * @brief Создаёт индивидуальный проект.
     * @param name Название проекта.
     * @param basePrice Базовая стоимость в целых рублях.
     * @param markup Наценка в целых процентах от базовой стоимости.
     * @throws std::invalid_argument Если название пустое, цена или наценка неположительна.
     */
    CustomProject(const std::string& name, const int basePrice, const int markup);
    /**
     * @brief Прибавляет к базовой стоимости наценку за индивидуальный проект.
     * @return Стоимость с учётом наценки в копейках.
     */
    long long getPrice() const noexcept override;

private:
    const int markup_ = 0;
};

}
