#include "ConstantGenerator.h"
#include "Exercise.h"
#include "IStreamGenerator.h"
#include "RandomGenerator.h"
#include "Task1.h"
#include "Task2.h"
#include "ZeroGenerator.h"

#include <exception>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

/** @brief Способ заполнения матрицы, выбранный пользователем. */
enum class FillMode : int {
    Keyboard = 1,
    Random = 2,
    Zero = 3,
    Constant = 4
};

/** @brief Алгоритм обработки матрицы, выбранный пользователем. */
enum class TaskMode : int {
    ReplaceMinimum = 1,
    DeleteColumns = 2
};

/**
 * @brief Запрашивает целое число в консоли.
 * @param prompt Ненулевая строка приглашения; nullptr запрещён.
 * @return Введённое целое число.
 * @throws std::invalid_argument Если prompt равен nullptr.
 * @throws std::runtime_error Если ввод не является целым числом.
 */
int readInt(const char* const prompt) {
    if (prompt == nullptr) {
        throw std::invalid_argument("Текст приглашения не задан");
    }
    std::cout << prompt;
    int value = 0;
    if (!(std::cin >> value)) {
        throw std::runtime_error("Ошибка ввода целого числа");
    }
    return value;
}

/**
 * @brief Запрашивает положительный размер матрицы.
 * @param prompt Ненулевая строка приглашения; nullptr запрещён.
 * @return Положительное число строк или столбцов.
 * @throws std::invalid_argument Если prompt равен nullptr или размер неположителен.
 * @throws std::runtime_error Если ввод не является целым числом.
 */
std::size_t readDimension(const char* const prompt) {
    if (prompt == nullptr) {
        throw std::invalid_argument("Текст приглашения не задан");
    }
    const int value = readInt(prompt);
    if (value <= 0) {
        throw std::invalid_argument("Размеры матрицы должны быть положительными");
    }
    return static_cast<std::size_t>(value);
}

}

/**
 * @brief Создаёт матрицу, выполняет выбранную задачу и выводит результат.
 * @return 0 при успехе, 1 при ошибке.
 */
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        const std::size_t rows = readDimension("Количество строк: ");
        const std::size_t columns = readDimension("Количество столбцов: ");
        if (rows > std::numeric_limits<std::size_t>::max() / columns) {
            throw std::length_error("Слишком большая матрица");
        }

        const FillMode fill_choice = static_cast<FillMode>(readInt("1/2/3/4: "));
        std::unique_ptr<miit::algebra::Generator> generator{};
        switch (fill_choice) {
        case FillMode::Keyboard:
            generator = std::make_unique<miit::algebra::IStreamGenerator>(std::cin);
            break;
        case FillMode::Random: {
            const int min = readInt("Минимум: ");
            const int max = readInt("Максимум: ");
            generator = std::make_unique<miit::algebra::RandomGenerator>(min, max);
            break;
        }
        case FillMode::Zero:
            generator = std::make_unique<miit::algebra::ZeroGenerator>();
            break;
        case FillMode::Constant: {
            const int value = readInt("Значение: ");
            generator = std::make_unique<miit::algebra::ConstantGenerator>(value);
            break;
        }
        default:
            throw std::invalid_argument("Неизвестный способ заполнения");
        }
        if (!generator) {
            throw std::runtime_error("Генератор не создан");
        }

        const TaskMode task_choice = static_cast<TaskMode>(readInt("1/2: "));
        if (fill_choice == FillMode::Keyboard) {
            std::cout << "Введите " << rows * columns << " элементов по строкам:\n";
        }
        std::unique_ptr<miit::algebra::Exercise> exercise{};
        switch (task_choice) {
        case TaskMode::ReplaceMinimum:
            exercise = std::make_unique<miit::algebra::Task1>(rows, columns, *generator);
            break;
        case TaskMode::DeleteColumns:
            exercise = std::make_unique<miit::algebra::Task2>(rows, columns, *generator);
            break;
        default:
            throw std::invalid_argument("Неизвестное задание");
        }
        if (!exercise) {
            throw std::runtime_error("Задание не создано");
        }

        std::cout << "Исходная матрица:\n" << exercise->matrix().toString() << '\n';
        exercise->solve();
        if (exercise->matrix().columns() == 0) {
            std::cout << "Все столбцы удалены.\n";
        } else {
            std::cout << "Результат:\n" << exercise->matrix().toString() << '\n';
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
