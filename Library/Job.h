#pragma once
#include "Project.h"

namespace miit::construction {

/** @brief Работа бригады по проекту заказчика. */
struct Job {
    Job(const int id, const std::string& name, const ProjectPtr& service, const bool isCompleted);
    const int teamId = 0;
    const std::string customer{};
    const ProjectPtr project{};
    const bool completed = false;
};

}
