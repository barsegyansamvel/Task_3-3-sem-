#pragma once
#include "Team.h"
#include "Job.h"
#include <map>
#include <optional>
#include <vector>

namespace miit::construction {

/** @brief Учитывает бригады и хранит историю заказов. */
class Company final {
public:
    Company(const std::map<int, Team>& teams, const std::vector<Job>& jobs);
    std::size_t countBusy() const noexcept;
    std::size_t countFree() const noexcept;
    /** @brief Возвращает пустое значение для свободной бригады. */
    std::optional<Job> currentJob(const int id) const;
    /** @brief Возвращает текущие работы заказчика. */
    std::vector<Job> getJobs(const std::string& customer) const;
    /** @brief Сумма выполненных работ заказчика в копейках. */
    long long getTotal(const std::string& customer) const;

private:
    std::map<int, Team> teams_{};
    std::vector<Job> jobs_{};
};

}
