/**
 * @file Logger.h
 * @author Студент ПГУ
 * @version 1.0
 * @date 2026
 * @brief Заголовочный файл модуля журналирования событий сервера.
 */

#pragma once
#include <string>
#include <fstream>

/**
 * @class Logger
 * @brief Класс для ведения журнала работы сервера.
 * @details Записывает информационные и критические сообщения с временными метками в файл и дублирует их в стандартный вывод.
 */
class Logger {
private:
    std::string logFilePath; ///< Путь к файлу журнала.
    std::ofstream logFile;   ///< Файловый поток для записи логов.

public:
    /**
     * @brief Конструктор класса Logger.
     * @param path Путь к файлу журнала (по умолчанию "/var/log/vcalc.log").
     * @throw CritServerError Если файл журнала не удалось открыть для записи.
     */
    explicit Logger(const std::string& path = "/var/log/vcalc.log");

    /**
     * @brief Деструктор класса Logger. Закрывает файловый поток журнала.
     */
    ~Logger();

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    /**
     * @brief Записывает сообщение в журнал событий.
     * @param msg Текст сообщения для записи.
     * @param isCritical Флаг критичности ошибки (true — [CRITICAL], false — [INFO]).
     */
    void writeLog(const std::string& msg, bool isCritical = false);
};

