#pragma once
#include <string>
#include <vector>
#include <cstdint>

class Communicator {
private:
    int clientSocket;
    bool recvAll(void* buffer, size_t size);

public:
    explicit Communicator(int socketFd);
    ~Communicator();

    bool receiveAuthMessage(std::string& login, std::string& salt, std::string& clientHash);
    void sendResponse(const std::string& status);
    bool receiveVectorCount(uint32_t& numVectors);
    bool receiveSingleVector(std::vector<float>& vectorData);
    void sendResult(float result);
};

