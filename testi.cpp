#include <UnitTest++/UnitTest++.h>
#include <fstream>
#include <cstdio>
#include <cmath>
#include <vector>
#include <sys/socket.h>
#include <unistd.h>
#include "Vector.h"
#include "HashProcessor.h"
#include "Logger.h"
#include "Communicator.h"
#include "Errors.h"

struct AuthDbFixture {
    std::string dbPath = "test_auth_base.conf";

    AuthDbFixture() {
        std::ofstream f(dbPath);
        f << "user:111111\n";
        f << "admin:SecretPass\r\n";
    }

    ~AuthDbFixture() {
        std::remove(dbPath.c_str());
    }
};

struct SocketPairFixture {
    int sv[2];

    SocketPairFixture() {
        socketpair(AF_UNIX, SOCK_STREAM, 0, sv);
    }

    ~SocketPairFixture() {
        close(sv[0]);
    }
};

SUITE(VectorTests) {
    TEST(SumPositiveAndNegative) {
        Vector v({1.5f, 2.5f, -1.0f, 4.0f});
        CHECK_CLOSE(7.0f, v.calculateSum(), 0.0001f);
    }

    TEST(SumEmptyVector) {
        Vector v(std::vector<float>{});
        CHECK_CLOSE(0.0f, v.calculateSum(), 0.0001f);
    }

    TEST(SumSingleElement) {
        Vector v({-42.5f});
        CHECK_CLOSE(-42.5f, v.calculateSum(), 0.0001f);
    }

    TEST(SumOverflowPositive) {
        Vector v({3.4e38f, 3.4e38f});
        float res = v.calculateSum();
        CHECK(std::isinf(res) && res > 0);
    }

    TEST(SumOverflowNegative) {
        Vector v({-3.4e38f, -3.4e38f});
        float res = v.calculateSum();
        CHECK(std::isinf(res) && res < 0);
    }
}

SUITE(AuthTests) {
    TEST(MissingDbThrowsCritError) {
        CHECK_THROW(HashProc("non_existent_db.conf"), CritServerError);
    }

    TEST(EmptyDbThrowsCritError) {
        std::string emptyPath = "empty_db.conf";
        std::ofstream f(emptyPath);
        f.close();

        CHECK_THROW(HashProc{emptyPath}, CritServerError);
        std::remove(emptyPath.c_str());
    }

    TEST_FIXTURE(AuthDbFixture, ValidAuthUpperCaseHash) {
        HashProc hp(dbPath);
        std::string salt = "0000000000000001";
        std::string hash = "2F4D2E3D55A7927FD29F1DC59D8CC50E";
        CHECK(hp.verifyMD5("user", salt, hash));
    }

    TEST_FIXTURE(AuthDbFixture, ValidAuthLowerCaseHashAndCRLF) {
        HashProc hp(dbPath);
        std::string salt = "0000000000000001";
        std::string hashLower = "4646923a567f367dd7333dbf03b4ec67";
        CHECK(hp.verifyMD5("admin", salt, hashLower));
    }


    TEST_FIXTURE(AuthDbFixture, InvalidPasswordReturnsFalse) {
        HashProc hp(dbPath);
        std::string salt = "0000000000000001";
        std::string wrongHash = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
        CHECK(!hp.verifyMD5("user", salt, wrongHash));
    }

    TEST_FIXTURE(AuthDbFixture, UnknownUserReturnsFalse) {
        HashProc hp(dbPath);
        std::string salt = "0000000000000001";
        std::string hash = "2F4D2E3D55A7927FD29F1DC59D8CC50E";
        CHECK(!hp.verifyMD5("unknown_user", salt, hash));
    }
}

SUITE(LoggerTests) {
    TEST(InvalidLogPathThrowsCritError) {
        CHECK_THROW(Logger("/invalid_dir_999/vcalc.log"), CritServerError);
    }

    TEST(WritesInfoAndCriticalEntries) {
        std::string logPath = "test_server.log";
        {
            Logger logger(logPath);
            logger.writeLog("Тестовое информационное сообщение", false);
            logger.writeLog("Тестовая критическая ошибка", true);
        }

        std::ifstream f(logPath);
        REQUIRE CHECK(f.is_open());

        std::string line1, line2;
        std::getline(f, line1);
        std::getline(f, line2);

        CHECK(line1.find("[INFO] Тестовое информационное сообщение") != std::string::npos);
        CHECK(line2.find("[CRITICAL] Тестовая критическая ошибка") != std::string::npos);

        f.close();
        std::remove(logPath.c_str());
    }
}

SUITE(CommunicatorTests) {
    TEST_FIXTURE(SocketPairFixture, ParseValidAuthMessage) {
        Communicator comm(sv[1]);
        std::string msg = "user00000000000000012F4D2E3D55A7927FD29F1DC59D8CC50E";
        send(sv[0], msg.c_str(), msg.size(), 0);

        std::string login, salt, hash;
        REQUIRE CHECK(comm.receiveAuthMessage(login, salt, hash));
        CHECK_EQUAL("user", login);
        CHECK_EQUAL("0000000000000001", salt);
        CHECK_EQUAL("2F4D2E3D55A7927FD29F1DC59D8CC50E", hash);
    }

    TEST_FIXTURE(SocketPairFixture, ShortAuthMessageThrowsInputError) {
        Communicator comm(sv[1]);
        std::string shortMsg = "user12345";
        send(sv[0], shortMsg.c_str(), shortMsg.size(), 0);

        std::string login, salt, hash;
        CHECK_THROW(comm.receiveAuthMessage(login, salt, hash), InputError);
    }

    TEST_FIXTURE(SocketPairFixture, ReceiveAndSendSingleVector) {
        Communicator comm(sv[1]);
        uint32_t len = 3;
        float data[3] = {1.5f, 2.5f, 3.0f};
        send(sv[0], &len, sizeof(len), 0);
        send(sv[0], data, sizeof(data), 0);

        std::vector<float> received;
        REQUIRE CHECK(comm.receiveSingleVector(received));
        REQUIRE CHECK_EQUAL(3u, received.size());
        CHECK_CLOSE(1.5f, received[0], 0.0001f);
        CHECK_CLOSE(2.5f, received[1], 0.0001f);
        CHECK_CLOSE(3.0f, received[2], 0.0001f);

        comm.sendResult(7.0f);
        float res = 0.0f;
        recv(sv[0], &res, sizeof(res), 0);
        CHECK_CLOSE(7.0f, res, 0.0001f);
    }
}

int main() {
    return UnitTest::RunAllTests();
}

