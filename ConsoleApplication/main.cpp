#include "Company.h"
#include "CustomProject.h"
#include "StandardProject.h"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace miit::construction;

namespace {
/** @brief Пункты меню в порядке их нумерации, начиная с выхода. */
enum class Action : int { Exit, Catalog, Teams, Current, CurrentByCustomer, Total };

/**
 * @brief Считывает строку из консоли целиком.
 * @param prompt Ненулевой указатель на текст приглашения.
 * @return Введённая строка без символа перевода строки.
 * @throws std::runtime_error Если прочитать строку не удалось.
 */
std::string readLine(const char* const prompt) {
    std::cout << prompt;
    std::string line{};
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Ввод завершён");
    }
    return line;
}

/**
 * @brief Считывает одно целое неотрицательное число.
 * @param prompt Ненулевой указатель на текст приглашения.
 * @return Введённое число.
 * @throws std::invalid_argument Если число отрицательно, не помещается в int или строка содержит посторонние символы.
 * @throws std::runtime_error Если прочитать строку не удалось.
 */
int readInt(const char* const prompt) {
    std::istringstream input{readLine(prompt)};
    int value = 0;
    char extra = 0;
    if (!(input >> value) || value < 0 || (input >> extra)) {
        throw std::invalid_argument("Введите целое неотрицательное число");
    }
    return value;
}

/**
 * @brief Выводит сумму в рублях с двумя цифрами после запятой.
 * @param price Неотрицательная сумма в копейках.
 */
void printPrice(const long long price) {
    constexpr int kopecksPerRuble = 100;
    constexpr int digits = 2;
    std::cout << price / kopecksPerRuble << ',' << std::setfill('0') << std::setw(digits)
              << price % kopecksPerRuble << " руб.\n";
}

/**
 * @brief Выводит название проекта и цену, вычисленную виртуальным методом getPrice().
 * @param project Проект любого производного типа.
 */
void printProject(const Project& project) {
    std::cout << project.getName() << " — ";
    printPrice(project.getPrice());
}

/**
 * @brief Выводит номер бригады, заказчика, состояние работы и сведения о проекте.
 * @param job Сведения о строительной работе.
 */
void printJob(const Job& job) {
    std::cout << "Бригада " << job.teamId << " | " << job.customer
              << (job.completed ? " | Выполнено | " : " | В работе | ");
    printProject(*job.project);
}

/**
 * @brief Выполняет один запрос пользователя и выводит результат.
 * @param action Выбранный пункт меню с 1 по 5.
 * @param company Компания, сведения о которой запрашивает пользователь.
 * @param catalog Каталог строительных проектов.
 * @throws std::invalid_argument Если выбран неизвестный пункт или некорректно введён номер бригады.
 * @throws std::out_of_range Если указанной бригады нет.
 * @throws std::overflow_error Если сумма выполненных работ не помещается в long long.
 * @throws std::runtime_error Если прочитать строку не удалось.
 */
void execute(const Action action, const Company& company, const std::vector<ProjectPtr>& catalog) {
    switch (action) {
        case Action::Catalog:
            for (std::size_t i = 0; i < catalog.size(); ++i) {
                std::cout << i + 1 << ". ";
                printProject(*catalog[i]);
            }
            break;
        case Action::Teams:
            std::cout << "Свободно: " << company.countFree() << ", занято: " << company.countBusy() << '\n';
            break;
        case Action::Current: {
            const auto job = company.currentJob(readInt("Номер бригады: "));
            if (job) {
                printJob(*job);
            } else {
                std::cout << "Бригада свободна\n";
            }
            break;
        }
        case Action::CurrentByCustomer: {
            const auto jobs = company.getJobs(readLine("Заказчик: "));
            if (jobs.empty()) {
                std::cout << "Текущих работ нет\n";
            }
            for (const auto& job : jobs) {
                printJob(job);
            }
            break;
        }
        case Action::Total:
            printPrice(company.getTotal(readLine("Заказчик: ")));
            break;
        default:
            throw std::invalid_argument("Нет такого пункта");
    }
}
}

/**
 * @brief Создаёт каталог и компанию, демонстрирует полиморфный обход и запускает меню.
 * @return Ноль при штатном завершении программы.
 */
int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    constexpr int housePrice = 1500000;
    constexpr int bathPrice = 500000;
    constexpr int markup = 20;
    const std::vector<ProjectPtr> catalog{
        std::make_shared<StandardProject>("Дачный дом по готовому проекту", housePrice),
        std::make_shared<CustomProject>("Дачный дом на заказ", housePrice, markup),
        std::make_shared<StandardProject>("Баня по готовому проекту", bathPrice),
        std::make_shared<CustomProject>("Баня на заказ", bathPrice, markup)
    };
    std::cout << "Строительная компания. Наценка за индивидуальный проект " << markup << "%\n";
    std::size_t number = 0;
    for (const auto& project : catalog) {
        std::cout << ++number << ". ";
        printProject(*project);
    }
    const Company company{
        {{1, {"Орлов", {"Белов", "Морозов"}}},
         {2, {"Петров", {"Волков", "Соколов"}}}},
        {{1, "Иванов", catalog[2], true},
         {1, "Иванов", catalog[1], false},
         {2, "Смирнов", catalog[3], true}}
    };
    std::cout << "Бригады 1 и 2. Заказчики Иванов и Смирнов.\n";
    while (std::cin) {
        try {
            const auto action = static_cast<Action>(readInt(
                "\n1 Услуги и цены | 2 Бригады | 3 Работа бригады | 4 Текущие работы заказчика\n"
                "5 Сумма выполненных работ | 0 Выход\n> "));
            if (action == Action::Exit) {
                break;
            }
            execute(action, company, catalog);
        } catch (const std::exception& error) {
            std::cout << error.what() << '\n';
        }
    }
    return 0;
}
