#pragma once
#include <stdexcept>
#include <string>

class Error : public std::runtime_error {
public:
    explicit Error(const std::string& msg) : std::runtime_error(msg) {}
};

class AuthError : public Error {
public:
    explicit AuthError(const std::string& msg) : Error("Ошибка аутентификации: " + msg) {}
};

class CritServerError : public Error {
public:
    explicit CritServerError(const std::string& msg) : Error("Критическая ошибка сервера: " + msg) {}
};

class InputError : public Error {
public:
    explicit InputError(const std::string& msg) : Error("Ошибка формата данных: " + msg) {}
};

