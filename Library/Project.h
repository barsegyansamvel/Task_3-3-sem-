#pragma once
#include <memory>
#include <string>

namespace miit::construction {

/** @brief Строительный проект с базовой ценой в целых рублях. */
class Project {
public:
    Project(const std::string& name, const int basePrice);
    virtual ~Project() = default;
    const std::string& getName() const noexcept;
    /** @brief Возвращает полную стоимость в копейках. */
    virtual long long getPrice() const noexcept = 0;

protected:
    static constexpr int kopecksPerRuble = 100;
    const int basePrice_ = 0;

private:
    const std::string name_{};
};

using ProjectPtr = std::shared_ptr<const Project>;

}
