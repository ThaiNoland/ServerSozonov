/**
 * @file Errors.h
 * @author Студент ПГУ
 * @version 1.0
 * @date 2026
 * @brief Иерархия классов исключений для обработки ошибок сервера.
 */

#pragma once
#include <stdexcept>
#include <string>

/**
 * @class Error
 * @brief Базовый класс исключений приложения.
 * @details Наследуется от std::runtime_error и служит основой для всех специализированных ошибок сервера.
 */
class Error : public std::runtime_error {
public:
    /**
     * @brief Конструктор базового исключения.
     * @param message Текстовое описание ошибки.
     */
    explicit Error(const std::string& message) : std::runtime_error(message) {}
};

/**
 * @class AuthError
 * @brief Исключение, возникающее при ошибках аутентификации клиента.
 */
class AuthError : public Error {
public:
    /**
     * @brief Конструктор ошибки аутентификации.
     * @param message Описание причины отказа в аутентификации.
     */
    explicit AuthError(const std::string& message) : Error("Ошибка аутентификации: " + message) {}
};

/**
 * @class CritServerError
 * @brief Исключение для критических ошибок, требующих остановки сервера.
 * @details Возникает при невозможности открыть файл БД, журнал или привязать сетевой сокет.
 */
class CritServerError : public Error {
public:
    /**
     * @brief Конструктор критической ошибки сервера.
     * @param message Описание критического сбоя.
     */
    explicit CritServerError(const std::string& message) : Error("Критическая ошибка сервера: " + message) {}
};

/**
 * @class InputError
 * @brief Исключение при получении некорректных данных от клиента или в параметрах.
 * @details Относится к некритическим ошибкам: сессия клиента прерывается, но сервер продолжает работу.
 */
class InputError : public Error {
public:
    /**
     * @brief Конструктор ошибки входных данных.
     * @param message Описание некорректных данных.
     */
    explicit InputError(const std::string& message) : Error("Ошибка входных данных: " + message) {}
};

