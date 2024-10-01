#ifndef SERVER_PROTOCOL_H
#define SERVER_PROTOCOL_H

#include "../common_src/socket.h"
#include <tuple>
#include <string>
#include <cstdint>

class ServerProtocol {
    public:
        ServerProtocol() = default;

        static void sendByte(Socket& socket, const unsigned char byte);

        static void sendString(Socket& socket, const std::string& command);

        static void sendReward(Socket& socket, const std::string& reward);
        
        static void sendNewBox(Socket& socket);

        static std::tuple<std::string, uint8_t> receiveData(Socket& socket);
};

#endif //SERVER_PROTOCOL_H