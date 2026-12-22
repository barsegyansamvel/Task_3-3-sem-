#pragma once
#include "Project.h"

namespace miit::construction {

/** @brief Работа бригады по проекту заказчика. */
struct Job {
    /**
     * @brief Создаёт запись о работе по выбранному проекту.
     * @param id Положительный номер бригады.
     * @param name Имя заказчика.
     * @param service Указатель на проект из каталога.
     * @param isCompleted Значение true для завершённой работы и false для текущей.
     * @throws std::invalid_argument Если номер неположителен, имя пусто или состоит из пробелов либо проект отсутствует.
     */
    Job(const int id, const std::string& name, const ProjectPtr& service, const bool isCompleted);
    const int teamId = 0;
    const std::string customer{};
    const ProjectPtr project{};
    const bool completed = false;
};

}
