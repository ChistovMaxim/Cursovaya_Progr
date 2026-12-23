#pragma once

#include <sockpp/stream_socket.h>
#include <string>
#include <cstdint>

const uint32_t MAX_MESSAGE_SIZE = 64 * 1024 * 1024;


void SendPacket(sockpp::stream_socket& sock, const std::string& data);

std::string ReceivePacket(sockpp::stream_socket& sock);