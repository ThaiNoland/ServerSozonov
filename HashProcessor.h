/**
 * @file HashProcessor.h
 * @author Студент ПГУ
 * @version 1.0
 * @date 2026
 * @brief Заголовочный файл модуля аутентификации клиентов по алгоритму MD5.
 */

#pragma once
#include <string>
#include <unordered_map>

/**
 * @class HashProc
 * @brief Класс для загрузки базы пользователей и проверки MD5-хешей с солью.
 * @details Использует библиотеку Crypto++ для вычисления хеша от конкатенации соли и пароля.
 */
class HashProc {
private:
    std::unordered_map<std::string, std::string> usersDb; ///< Словарь учетных записей (логин -> пароль).

    /**
     * @brief Загружает учетные записи пользователей из текстового файла.
     * @param dbPath Путь к файлу базы клиентов формата "логин:пароль".
     * @throw CritServerError Если файл не открывается или не содержит ни одной валидной записи.
     */
    void loadDatabase(const std::string& dbPath);

public:
    /**
     * @brief Конструктор обработчика аутентификации.
     * @param dbPath Путь к файлу конфигурации с базой клиентов (по умолчанию "/etc/vcalc.conf").
     * @throw CritServerError При ошибке загрузки базы данных пользователей.
     */
    explicit HashProc(const std::string& dbPath = "/etc/vcalc.conf");

    /**
     * @brief Проверяет подлинность клиента по логину, соли и хешу.
     * @param login Идентификатор клиента.
     * @param saltStr Шестнадцатеричная строка соли (16 символов).
     * @param clientHashStr Шестнадцатеричный MD5-хеш, полученный от клиента (32 символа).
     * @return true, если пользователь найден и вычисленный хеш совпадает с присланным; иначе false.
     */
    bool verifyMD5(const std::string& login, const std::string& saltStr, const std::string& clientHashStr) const;
};

