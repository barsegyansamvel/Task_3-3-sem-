#pragma once
#include <string>
#include <vector>

namespace miit::construction {

/** @brief Бригада из мастера и рабочих. */
struct Team {
    Team(const std::string& foremanName, const std::vector<std::string>& workerNames);
    const std::string foreman{};
    const std::vector<std::string> workers{};
};

}
