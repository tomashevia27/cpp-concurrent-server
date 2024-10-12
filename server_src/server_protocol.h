#ifndef SERVER_PROTOCOL_H
#define SERVER_PROTOCOL_H

#include <cstdint>
#include <string>
#include <tuple>

#include "../common_src/socket.h"

class ServerProtocol {
public:
    ServerProtocol() = default;

    static void sendByte(Socket& socket, const unsigned char byte);

    static void sendString(Socket& socket, const std::string& command);

    static void sendReward(Socket& socket, const std::string& reward);

    static void sendNewBox(Socket& socket);

    static std::tuple<std::string, uint8_t> receiveData(Socket& socket);
    static void sendMessage(Socket& socket, std::string basicString);
};

#endif  // SERVER_PROTOCOL_H
