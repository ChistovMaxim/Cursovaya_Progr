#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>


#ifdef _WIN32
#include <windows.h>
#endif

#include <sockpp/tcp_connector.h>

#include "Protocol.hpp"
#include "PPM.hpp"

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    sockpp::initialize();

    try {
        std::string ip;
        std::string path;
        std::string number;
        std::string resultPath;

        std::cout << "Введите IP сервера: ";
        std::getline(std::cin, ip);

        if (ip.empty()) {
            ip = "127.0.0.1";
        }

        std::cout << "Введите путь к PPM: ";
        std::getline(std::cin, path);

        std::ifstream file(path);

        if (!file) {
            throw std::runtime_error("Не удалось открыть файл");
        }

        Image image = ReadPPM(file);

        std::cout << "1. Инверсия\n";
        std::cout << "2. Оттенки серого\n";
        std::cout << "3. Размытие\n";

        std::getline(std::cin, number);

        if (number != "1" && number != "2" && number != "3") {
            throw std::invalid_argument("Нет такого фильтра, дорогой!");
        }

        std::ostringstream data;
        WritePPM(data, image);

        std::string request = number + data.str();

        sockpp::tcp_connector client;

        if (!client.connect(sockpp::inet_address(ip, 12345))) {
            throw std::runtime_error("Ошибка подключения к серверу");
        }

        SendPacket(client, request);

        std::string answer = ReceivePacket(client);

        if (answer.empty()) {
            throw std::runtime_error("Пустой ответ сервера");
        }

        if (answer[0] != '0') {
            throw std::runtime_error(answer.substr(1));
        }

        std::istringstream inp(answer.substr(1));
        Image result = ReadPPM(inp);

        std::cout << "Куда сохранить результат: ";
        std::getline(std::cin, resultPath);

        std::ofstream out(resultPath);

        if (!out) {
            throw std::runtime_error("Ошибка открытия файла");
        }

        WritePPM(out, result);

        std::cout << "Готово!\n";
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }

    return 0;
}