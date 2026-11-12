#include <iostream>
#include <string>
#include <boost/program_options.hpp>
#include "Server.h"
#include "Logger.h"

namespace po = boost::program_options;

int main(int argc, char** argv) {
    try {
        int port = 33333;
        std::string dbPath = "/etc/vcalc.conf";
        std::string logPath = "/var/log/vcalc.log";

        po::options_description desc("Доступные параметры командной строки");
        desc.add_options()
            ("help,h", "Показать справку по использованию программы")
            ("database,d", po::value<std::string>(&dbPath)->default_value("/etc/vcalc.conf"), "Имя файла с базой клиентов")
            ("log,l", po::value<std::string>(&logPath)->default_value("/var/log/vcalc.log"), "Имя файла с журналом работы")
            ("port,p", po::value<int>(&port)->default_value(33333), "Номер порта для работы сервера");

        if (argc == 1) {
            std::cout << "Сервер обработки векторов (Вариант 33)\n" << desc << std::endl;
            return 0;
        }

        po::variables_map vm;
        po::store(po::parse_command_line(argc, argv, desc), vm);
        
        if (vm.count("help")) {
            std::cout << "Сервер обработки векторов (Вариант 33)\n" << desc << std::endl;
            return 0;
        }

        po::notify(vm);

        if (port < 1 || port > 65535) {
            std::cerr << "Ошибка: некорректный номер порта." << std::endl;
            return 1;
        }

        Logger logger(logPath);
        Server server(port, dbPath, logger);
        server.start();

    } catch (const boost::program_options::error& e) {
        std::cerr << "Ошибка параметров командной строки: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Критическая ошибка сервера: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}

