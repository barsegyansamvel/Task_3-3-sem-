#include "Job.h"
#include <stdexcept>

namespace miit::construction {

Job::Job(const int id, const std::string& name, const ProjectPtr& service, const bool isCompleted)
    : teamId(id), customer(name), project(service), completed(isCompleted) {
    if (id <= 0 || !project || customer.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("Некорректные данные о работе");
    }
}

}
