#pragma once
#include <string>
#include <vector>

namespace miit::construction {

/** @brief Бригада из мастера и рабочих. */
struct Team {
    /**
     * @brief Формирует бригаду из мастера и рабочих.
     * @param foremanName Имя мастера.
     * @param workerNames Имена рабочих бригады.
     * @throws std::invalid_argument Если список рабочих пуст или хотя бы одно имя не содержит непробельных символов.
     */
    Team(const std::string& foremanName, const std::vector<std::string>& workerNames);
    const std::string foreman{};
    const std::vector<std::string> workers{};
};

}
