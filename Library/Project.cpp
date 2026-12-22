#include "Project.h"
#include <stdexcept>

namespace miit::construction {

Project::Project(const std::string& name, const int basePrice)
    : basePrice_(basePrice), name_(name) {
    if (name.empty() || basePrice <= 0) {
        throw std::invalid_argument("Укажите название и положительную цену проекта");
    }
}

const std::string& Project::getName() const noexcept {
    return name_;
}

}
