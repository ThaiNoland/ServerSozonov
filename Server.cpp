#include "Server.h"
#include "Communicator.h"
#include "Vector.h"
#include "Errors.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>

Server::Server(int serverPort, const std::string& authDb, Logger& logRef) 
    : serverSocket(-1), port(serverPort), isRunning(false), logger(logRef), hashProcessor(authDb) {
    logger.writeLog("База пользователей успешно загружена из: " + authDb);
}

Server::~Server() {
    stop();
}

void Server::stop() {
    if (serverSocket >= 0) {
        close(serverSocket);
        serverSocket = -1;
    }
    isRunning = false;
}

void Server::start() {
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1) {
        throw CritServerError("Не удалось создать сокет сервера");
    }

    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == -1) {
        throw CritServerError("Ошибка привязки bind к порту " + std::to_string(port));
    }

    if (listen(serverSocket, 5) == -1) {
        throw CritServerError("Ошибка перевода сокета в режим прослушивания listen");
    }

    isRunning = true;
    logger.writeLog("Сервер успешно запущен на порту " + std::to_string(port) + "...");

    while (isRunning) {
        sockaddr_in clientAddr;
        socklen_t clientLen = sizeof(clientAddr);
        int clientSocketFd = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientLen);
        
        if (clientSocketFd >= 0) {
            handleClient(clientSocketFd);
        }
    }
}

void Server::handleClient(int clientSocketFd) {
    struct timeval timeout {180, 0};
    setsockopt(clientSocketFd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    Communicator comm(clientSocketFd);
    std::string login, salt, clientHash;
    
    try {
        if (!comm.receiveAuthMessage(login, salt, clientHash) || 
            !hashProcessor.verifyMD5(login, salt, clientHash)) {
            
            logger.writeLog("Провал аутентификации для пользователя: " + login, false);
            comm.sendResponse("ERR");
            return;
        }

        comm.sendResponse("OK");
        logger.writeLog("Пользователь успешно авторизован: " + login);

        uint32_t numVectors = 0;
        if (!comm.receiveVectorCount(numVectors)) {
            throw InputError("Не удалось получить количество векторов от клиента " + login);
        }

        for (uint32_t i = 0; i < numVectors; ++i) {
            std::vector<float> vectorData;
            if (!comm.receiveSingleVector(vectorData)) {
                throw InputError("Ошибка при чтении вектора №" + std::to_string(i + 1));
            }

            Vector mathVector(vectorData);
            float vectorSum = mathVector.calculateSum();
            comm.sendResult(vectorSum);
        }

        logger.writeLog("Обработано векторов: " + std::to_string(numVectors) + " для пользователя " + login);

    } catch (const InputError& e) {
        logger.writeLog(e.what(), false);
        comm.sendResponse("ERR");
    } catch (const Error& e) {
        logger.writeLog(e.what(), false);
    } catch (const std::exception& e) {
        logger.writeLog("Неизвестная ошибка сессии: " + std::string(e.what()), false);
    }
}

