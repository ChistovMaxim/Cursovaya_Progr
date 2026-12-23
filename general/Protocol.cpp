#include "Protocol.hpp"
#include <stdexcept>

void SendPacket(sockpp::stream_socket& sock, const std::string& data) {

    if (data.size() > MAX_MESSAGE_SIZE) {
        throw std::invalid_argument("Слишком большое сообщение");
    }

    uint32_t size = static_cast<uint32_t>(data.size());
    uint32_t netSize = htonl(size);
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    auto res = sock.write_n(&netSize, sizeof(netSize)); //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    if (res < 0 || res != sizeof(netSize)) {
        throw std::runtime_error("Ошибка отправки размера");
    }

    res = sock.write_n(data.data(), data.size());

    if (res < 0 || res != data.size()) {
        throw std::runtime_error("Ошибка отправки данных");
    }
}

std::string ReceivePacket(sockpp::stream_socket& sock) {

    uint32_t netSize = 0;
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    auto res = sock.read_n(&netSize, sizeof(netSize));
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    if (res < 0 || res != sizeof(netSize)) {
        throw std::runtime_error("Ошибка получения размера");
    }

    uint32_t size = ntohl(netSize);

    if (size > MAX_MESSAGE_SIZE) {
        throw std::invalid_argument("Слишком большое сообщение");
    }

    std::string data(size, '\0');

    res = sock.read_n(data.data(), size);

    if (res < 0 || res != size) {
        throw std::runtime_error("Ошибка получения данных");
    }

    return data;
}