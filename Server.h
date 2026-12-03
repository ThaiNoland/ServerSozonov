/**
 * @file Server.h
 * @author Студент ПГУ
 * @version 1.0
 * @date 2026
 * @brief Заголовочный файл главного управляющего класса многоклиентского TCP-сервера.
 */

#pragma once
#include <string>
#include "Logger.h"
#include "HashProcessor.h"

/**
 * @class Server
 * @brief Главный класс сервера обработки векторов.
 * @details Управляет жизненным циклом прослушивающего сокета, принимает входящие подключения и координирует аутентификацию и вычисления.
 */
class Server {
private:
    int serverSocket;       ///< Дескриптор прослушивающего TCP-сокета сервера.
    int port;               ///< Сетевой порт для приема подключений.
    bool isRunning;         ///< Флаг активности основного цикла сервера.
    Logger& logger;         ///< Ссылка на объект журнала событий.
    HashProc hashProcessor; ///< Объект проверки аутентификации клиентов.

    /**
     * @brief Обслуживает полный сеанс работы с одним подключенным клиентом.
     * @param clientSocketFd Дескриптор сокета подключенного клиента.
     */
    void handleClient(int clientSocketFd);

public:
    /**
     * @brief Конструктор сервера.
     * @param serverPort Номер порта TCP для прослушивания.
     * @param authDb Путь к файлу базы пользователей.
     * @param logRef Ссылка на инициализированный объект Logger.
     * @throw CritServerError При ошибке загрузки базы пользователей.
     */
    Server(int serverPort, const std::string& authDb, Logger& logRef);

    /**
     * @brief Деструктор сервера. Останавливает работу и закрывает сокет.
     */
    ~Server();

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    /**
     * @brief Инициализирует сокет, привязывает его к порту и запускает бесконечный цикл приема клиентов.
     * @throw CritServerError При ошибках системных вызовов socket(), bind() или listen().
     */
    void start();

    /**
     * @brief Останавливает работу сервера и закрывает прослушивающий сокет.
     */
    void stop();
};

