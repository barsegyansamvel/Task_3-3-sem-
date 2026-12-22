#include "Team.h"
#include <algorithm>
#include <stdexcept>

namespace miit::construction {

Team::Team(const std::string& foremanName, const std::vector<std::string>& workerNames)
    : foreman(foremanName), workers(workerNames) {
    /**
     * @brief Проверяет имя участника бригады.
     * @param name Проверяемая строка.
     * @return true, если строка пуста или содержит только пробельные символы.
     */
    const auto blank = [](const std::string& name) {
        return name.find_first_not_of(" \t\r\n") == std::string::npos;
    };
    if (blank(foreman) || workers.empty() || std::any_of(workers.begin(), workers.end(), blank)) {
        throw std::invalid_argument("Укажите мастера и рабочих");
    }
}

}
