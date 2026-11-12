#include "Communicator.h"
#include "Errors.h"
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>

Communicator::Communicator(int socketFd) : clientSocket(socketFd) {}

Communicator::~Communicator() {
    if (clientSocket >= 0) {
        close(clientSocket);
    }
}

bool Communicator::recvAll(void* buffer, size_t size) {
    size_t bytesReceived = 0;
    char* dataPtr = static_cast<char*>(buffer);

    while (bytesReceived < size) {
        ssize_t rc = recv(clientSocket, dataPtr + bytesReceived, size - bytesReceived, 0);
        if (rc <= 0) {
            return false;
        }
        bytesReceived += static_cast<size_t>(rc);
    }
    return true;
}

bool Communicator::receiveAuthMessage(std::string& login, std::string& salt, std::string& clientHash) {
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    
    ssize_t bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytesRead <= 0) {
        return false;
    }

    std::string authStr(buffer, static_cast<size_t>(bytesRead));
    while (!authStr.empty() && (authStr.back() == '\n' || authStr.back() == '\r')) {
        authStr.pop_back();
    }

    const size_t saltLen = 16;
    const size_t hashLen = 32;
    
    if (authStr.length() <= (saltLen + hashLen)) {
        throw InputError("Некорректный формат строки аутентификации");
    }

    size_t loginLen = authStr.length() - saltLen - hashLen;
    login = authStr.substr(0, loginLen);
    salt = authStr.substr(loginLen, saltLen);
    clientHash = authStr.substr(loginLen + saltLen, hashLen);

    return true;
}

void Communicator::sendResponse(const std::string& status) {
    send(clientSocket, status.c_str(), status.length(), 0);
}

bool Communicator::receiveVectorCount(uint32_t& numVectors) {
    return recvAll(&numVectors, sizeof(numVectors));
}

bool Communicator::receiveSingleVector(std::vector<float>& vectorData) {
    uint32_t vectorLen = 0;
    if (!recvAll(&vectorLen, sizeof(vectorLen))) {
        return false;
    }

    if (vectorLen > 10000000) {
        throw InputError("Превышен максимально допустимый размер вектора");
    }

    vectorData.resize(vectorLen);
    if (vectorLen == 0) {
        return true;
    }

    return recvAll(vectorData.data(), vectorLen * sizeof(float));
}

void Communicator::sendResult(float result) {
    send(clientSocket, &result, sizeof(result), 0);
}

