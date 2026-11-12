#pragma once
#include <string>
#include "Logger.h"
#include "HashProcessor.h"

class Server {
private:
    int serverSocket;
    int port;
    bool isRunning;
    Logger& logger;
    HashProc hashProcessor;

public:
    Server(int serverPort, const std::string& authDb, Logger& logRef);
    ~Server();

    void start();
    void stop();
    void handleClient(int clientSocketFd);
};

