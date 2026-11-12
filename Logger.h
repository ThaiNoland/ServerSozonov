#pragma once
#include <string>
#include <fstream>

class Logger {
private:
    std::string logFilePath;
    std::ofstream logFile;

public:
    explicit Logger(const std::string& path = "/var/log/vcalc.log");
    ~Logger();
    void writeLog(const std::string& msg, bool isCritical = false);
};

