#pragma once
#include <string>
#include <unordered_map>

class HashProc {
private:
    std::unordered_map<std::string, std::string> usersDb;
    void loadDatabase(const std::string& dbPath);

public:
    explicit HashProc(const std::string& dbPath = "/etc/vcalc.conf");
    bool verifyMD5(const std::string& login, const std::string& saltStr, const std::string& clientHashStr) const;
};

