#ifndef SERVER_PROTOCOL_H
#define SERVER_PROTOCOL_H

#include <cstdint>
#include <string>
#include <tuple>

#include "../common_src/message.h"
#include "../common_src/socket.h"

class ServerProtocol {
public:
    ServerProtocol() = default;

    static void sendByte(Socket& socket, unsigned char byte);

    static void sendString(Socket& socket, const std::string& command);

    // static void sendReward(Socket& socket, const std::string& message);
    static void sendReward(Socket& socket, const Message& message);

    static void sendNewBox(Socket& socket);

    static std::tuple<std::string, uint8_t> receiveData(Socket& socket);
};

#endif  // SERVER_PROTOCOL_H
