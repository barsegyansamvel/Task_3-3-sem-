#pragma once

namespace miit::algebra {

/** @brief Абстрактный источник целых чисел для заполнения матрицы. */
class Generator {
public:
    /** @brief Виртуальный деструктор для безопасного удаления через указатель на базовый класс. */
    virtual ~Generator() = default;
    /**
     * @brief Выдаёт очередное число заданным в наследнике способом.
     * @return Следующее целое число.
     */
    virtual int generate() const = 0;

protected:
    /** @brief Конструирует базовую часть объекта-наследника. */
    Generator();
};

}
