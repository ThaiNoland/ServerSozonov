#include "HashProcessor.h"
#include "Errors.h"
#include <fstream>
#include <algorithm>
#include <cctype>

#define CRYPTOPP_ENABLE_NAMESPACE_WEAK 1
#include <crypto++/md5.h>
#include <crypto++/cryptlib.h>
#include <crypto++/filters.h>
#include <crypto++/hex.h>

HashProc::HashProc(const std::string& dbPath) {
    loadDatabase(dbPath);
}

void HashProc::loadDatabase(const std::string& dbPath) {
    std::ifstream file(dbPath);
    if (!file.is_open()) {
        throw CritServerError("Не удалось открыть файл базы клиентов: " + dbPath);
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        size_t delimiterPos = line.find(':');
        if (delimiterPos != std::string::npos && delimiterPos > 0) {
            std::string login = line.substr(0, delimiterPos);
            std::string password = line.substr(delimiterPos + 1);
            usersDb[login] = password;
        }
    }

    if (usersDb.empty()) {
        throw CritServerError("База клиентов пуста или имеет неверный формат: " + dbPath);
    }
}

bool HashProc::verifyMD5(const std::string& login, const std::string& saltStr, const std::string& clientHashStr) const {
    auto it = usersDb.find(login);
    if (it == usersDb.end()) {
        return false;
    }

    std::string dataToHash = saltStr + it->second;
    std::string computedHash;

    try {
        CryptoPP::Weak::MD5 md5;
        CryptoPP::StringSource ss(dataToHash, true,
            new CryptoPP::HashFilter(md5,
                new CryptoPP::HexEncoder(
                    new CryptoPP::StringSink(computedHash),
                    true
                )
            )
        );

        std::string upperClientHash = clientHashStr;
        std::transform(upperClientHash.begin(), upperClientHash.end(), upperClientHash.begin(),
                       [](unsigned char c) { return std::toupper(c); });

        return (computedHash == upperClientHash);
    } catch (...) {
        return false;
    }
}

