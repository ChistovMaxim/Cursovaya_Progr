#include <iostream>
#include <sstream>
#include <string>
#include <sockpp/tcp_acceptor.h>


#ifdef _WIN32
#include <windows.h>
#endif


#include "Protocol.hpp"
#include "PPM.hpp"
#include "Invert.hpp"
#include "Gray.hpp"
#include "Blur.hpp"

std::string ProcessRequest(const std::string& request) {
    try {
        if (request.empty()) {
            throw std::invalid_argument("Пустой запрос");
        }

        char number = request[0];

        InvertFilter invert;
        GrayscaleFilter gray;
        BlurFilter blur;

        IFilter* filtr = nullptr; 

        switch (number) {
            case '1': filtr = &invert; break;
            case '2': filtr = &gray; break;
            case '3': filtr = &blur; break;
            default: throw std::invalid_argument("Нет такого фильтра");
        }

        std::istringstream inp(request.substr(1));

        Image image = ReadPPM(inp);
        Image result = filtr->Perform(image);  // !!!!!!!!

        std::ostringstream out;
        WritePPM(out, result);

        return "0" + out.str();
    }
    catch (const std::exception& e) {
        return std::string("1") + e.what(); // !!!!
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    sockpp::initialize();

    sockpp::tcp_acceptor server(12345);

    if (!server) {
        std::cerr << "Сервер не завелся\n";
        return 1;
    }

    std::cout << "Сервер работает\n";

    while (true) { // !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        sockpp::tcp_socket client = server.accept();

        if (!client) {
            std::cerr << "Ошибка подключения\n";
            return 1;
        }

        try {
            std::string request = ReceivePacket(client);
            std::string answer = ProcessRequest(request);

            SendPacket(client, answer);

            std::cout << "Картинка обработана\n";
        }
        catch (const std::exception& e) {
            std::cerr << e.what() << "\n";
        }
    }

    return 0;
}