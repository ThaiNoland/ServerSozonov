/**
 * @file Vector.h
 * @author Студент ПГУ
 * @version 1.0
 * @date 2026
 * @brief Заголовочный файл вычислительного модуля (Вариант 33).
 */

#pragma once
#include <vector>

/**
 * @class Vector
 * @brief Класс для хранения вектора вещественных чисел и вычисления их суммы.
 * @details Реализует обработку переполнения типа float с возвратом положительной или отрицательной бесконечности.
 */
class Vector {
private:
    std::vector<float> values; ///< Элементы числового вектора типа float.

public:
    /**
     * @brief Конструктор по умолчанию (создает пустой вектор).
     */
    Vector() = default;

    /**
     * @brief Конструктор с инициализацией элементами вектора.
     * @param data Константная ссылка на вектор исходных значений float.
     */
    explicit Vector(const std::vector<float>& data);

    /**
     * @brief Вычисляет сумму всех элементов вектора.
     * @return Сумма элементов типа float, либо +inf / -inf при выходе за пределы диапазона float.
     */
    float calculateSum() const;
};

