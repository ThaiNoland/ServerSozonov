/**
 * @file Communicator.h
 * @author Студент ПГУ
 * @version 1.0
 * @date 2026
 * @brief Заголовочный файл модуля сетевого обмена данными с клиентом.
 */

#pragma once
#include <string>
#include <vector>
#include <cstdint>

/**
 * @class Communicator
 * @brief Класс для приема и передачи сообщений по протоколу TCP в рамках одной клиентской сессии.
 * @details Реализует принудительное дочитывание пакетов и закрытие клиентского сокета в деструкторе (RAII).
 */
class Communicator {
private:
    int clientSocket; ///< Дескриптор клиентского TCP-сокета.

    /**
     * @brief Гарантированно считывает заданное количество байтов из сокета.
     * @param buffer Указатель на буфер для записи принятых данных.
     * @param length Количество байтов, которое необходимо прочитать.
     * @return true при успешном чтении всех байтов, false при обрыве соединения или таймауте.
     */
    bool recvAll(void* buffer, size_t length);

public:
    /**
     * @brief Конструктор сетевого коммуникатора.
     * @param socketFd Дескриптор подключенного клиентского сокета.
     */
    explicit Communicator(int socketFd);

    /**
     * @brief Деструктор сетевого коммуникатора. Закрывает клиентский сокет.
     */
    ~Communicator();

    Communicator(const Communicator&) = delete;
    Communicator& operator=(const Communicator&) = delete;

    /**
     * @brief Принимает и разбирает строку аутентификации формата LOGIN || SALT16 || HASH16.
     * @param[out] login Извлеченный логин пользователя.
     * @param[out] salt Извлеченная соль длиной 16 символов.
     * @param[out] hash Извлеченный MD5-хеш длиной 32 символа.
     * @return true при успешном приеме и разборе сообщения, false при обрыве связи.
     * @throw InputError Если длина принятого сообщения меньше минимально допустимой (49 байт).
     */
    bool receiveAuthMessage(std::string& login, std::string& salt, std::string& hash);

    /**
     * @brief Отправляет клиенту текстовый статус выполнения ("OK" или "ERR").
     * @param response Строка ответа сервера.
     */
    void sendResponse(const std::string& response);

    /**
     * @brief Принимает от клиента количество векторов для обработки (uint32_t).
     * @param[out] count Переменная для сохранения количества векторов.
     * @return true при успешном приеме, false при ошибке чтения из сокета.
     */
    bool receiveVectorCount(uint32_t& count);

    /**
     * @brief Принимает один вектор вещественных чисел (длину uint32_t и массив элементов float).
     * @param[out] vec Вектор для сохранения принятых элементов.
     * @return true при успешном приеме вектора, false при ошибке чтения из сокета.
     * @throw InputError Если заявленный размер вектора превышает допустимый лимит (10 000 000 элементов).
     */
    bool receiveSingleVector(std::vector<float>& vec);

    /**
     * @brief Отправляет клиенту результат вычисления по одному вектору (float).
     * @param result Вычисленная сумма элементов вектора.
     */
    void sendResult(float result);
};

