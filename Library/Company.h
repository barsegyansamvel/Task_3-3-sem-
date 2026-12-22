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
    /**
     * @brief Создаёт компанию и проверяет распределение работ между бригадами.
     * @param teams Бригады, упорядоченные по номерам.
     * @param jobs Текущие и завершённые работы.
     * @throws std::invalid_argument Если номер бригады неположителен, работа относится к неизвестной бригаде или одна бригада занята на нескольких объектах.
     */
    Company(const std::map<int, Team>& teams, const std::vector<Job>& jobs);
    /**
     * @brief Подсчитывает бригады, выполняющие работы.
     * @return Количество занятых бригад.
     */
    std::size_t countBusy() const noexcept;
    /**
     * @brief Вычитает число занятых бригад из общего количества.
     * @return Количество свободных бригад.
     */
    std::size_t countFree() const noexcept;
    /**
     * @brief Ищет незавершённую работу бригады.
     * @param id Номер бригады.
     * @return Найденная работа или std::nullopt, если бригада свободна.
     * @throws std::out_of_range Если бригады с таким номером нет.
     */
    std::optional<Job> currentJob(const int id) const;
    /**
     * @brief Отбирает текущие работы заказчика.
     * @param customer Имя заказчика с учётом регистра.
     * @return Список незавершённых работ в исходном порядке или пустой вектор.
     */
    std::vector<Job> getJobs(const std::string& customer) const;
    /**
     * @brief Суммирует стоимость завершённых работ заказчика.
     * @param customer Имя заказчика с учётом регистра.
     * @return Итоговая сумма в копейках или ноль, если выполненных работ нет.
     * @throws std::overflow_error Если сумма превышает максимальное значение long long.
     */
    long long getTotal(const std::string& customer) const;

private:
    std::map<int, Team> teams_{};
    std::vector<Job> jobs_{};
};

}
