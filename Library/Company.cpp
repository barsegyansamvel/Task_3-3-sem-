#include "Company.h"
#include <algorithm>
#include <limits>
#include <set>
#include <stdexcept>

namespace miit::construction {

Company::Company(const std::map<int, Team>& teams, const std::vector<Job>& jobs)
    : teams_(teams), jobs_(jobs) {
    if (!teams_.empty() && teams_.begin()->first <= 0) {
        throw std::invalid_argument("Номер бригады должен быть положительным");
    }
    std::set<int> busy{};
    for (const auto& job : jobs_) {
        if (!teams_.contains(job.teamId)) {
            throw std::invalid_argument("Бригада не найдена");
        }
        if (!job.completed && !busy.insert(job.teamId).second) {
            throw std::invalid_argument("Бригада занята на двух объектах");
        }
    }
}

std::size_t Company::countBusy() const noexcept {
    /**
     * @brief Проверяет, занимает ли работа бригаду.
     * @param job Проверяемая работа.
     * @return true, если работа ещё не завершена.
     */
    return std::count_if(jobs_.begin(), jobs_.end(), [](const Job& job) {
        return !job.completed;
    });
}

std::size_t Company::countFree() const noexcept {
    return teams_.size() - countBusy();
}

std::optional<Job> Company::currentJob(const int id) const {
    if (!teams_.contains(id)) {
        throw std::out_of_range("Нет такой бригады");
    }
    for (const auto& job : jobs_) {
        if (job.teamId == id && !job.completed) {
            return job;
        }
    }
    return std::nullopt;
}

std::vector<Job> Company::getJobs(const std::string& customer) const {
    std::vector<Job> result{};
    for (const auto& job : jobs_) {
        if (job.customer == customer && !job.completed) {
            result.push_back(job);
        }
    }
    return result;
}

long long Company::getTotal(const std::string& customer) const {
    long long total = 0;
    for (const auto& job : jobs_) {
        if (job.customer == customer && job.completed) {
            const long long price = job.project->getPrice();
            if (price > std::numeric_limits<long long>::max() - total) {
                throw std::overflow_error("Сумма слишком велика");
            }
            total += price;
        }
    }
    return total;
}

}
