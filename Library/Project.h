#pragma once
#include <memory>
#include <string>

namespace miit::construction {

/** @brief Строительный проект с базовой ценой в целых рублях. */
class Project {
public:
    /**
     * @brief Инициализирует общие данные строительного проекта.
     * @param name Название проекта.
     * @param basePrice Базовая стоимость в целых рублях.
     * @throws std::invalid_argument Если название пустое или стоимость неположительна.
     */
    Project(const std::string& name, const int basePrice);
    /** @brief Обеспечивает корректное уничтожение наследников через базовый указатель. */
    virtual ~Project() = default;
    /**
     * @brief Получает название проекта.
     * @return Ссылка на название, действительная в течение жизни проекта.
     */
    const std::string& getName() const noexcept;
    /**
     * @brief Вычисляет стоимость по правилам конкретного вида проекта.
     * @return Итоговая стоимость в копейках.
     */
    virtual long long getPrice() const noexcept = 0;

protected:
    static constexpr int kopecksPerRuble = 100;
    const int basePrice_ = 0;

private:
    const std::string name_{};
};

/** @brief Умный указатель для совместного хранения проекта в каталоге и работах. */
using ProjectPtr = std::shared_ptr<const Project>;

}
