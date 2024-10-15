#include "server_protocol.h"

#include <stdexcept>
#include <unordered_map>
#include <vector>

#include <arpa/inet.h>

#include "../common_src/liberror.h"

void ServerProtocol::sendByte(Socket& socket, const unsigned char byte) {
    bool was_closed = false;
    socket.sendall(&byte, sizeof(byte), &was_closed);
    if (was_closed)
        throw LibError(errno, "socket closed");
}

void ServerProtocol::sendString(Socket& socket, const std::string& command) {
    bool was_closed = false;

    uint16_t string_length = htons(uint16_t(command.size()));
    socket.sendall(&string_length, sizeof(uint16_t), &was_closed);
    if (was_closed)
        throw LibError(errno, "socket closed");

    socket.sendall(command.data(), command.size(), &was_closed);
    if (was_closed)
        throw LibError(errno, "socket closed");
}

void ServerProtocol::sendReward(Socket& socket, const Message& message) {
    sendByte(socket, 0x06);
    sendByte(socket, 0x04);

    const std::string& player_name = message.get_player_name();
    uint8_t reward_id = message.get_reward_id();

    sendString(socket, player_name);
    sendByte(socket, reward_id);
}

void ServerProtocol::sendNewBox(Socket& socket) {
    sendByte(socket, 0x06);
    sendByte(socket, 0x05);
}

std::tuple<std::string, uint8_t> ServerProtocol::receiveData(Socket& socket) {
    unsigned char byte;
    bool was_closed = false;

    socket.recvall(&byte, 1, &was_closed);
    if (was_closed)
        throw LibError(errno, "socket closed");
    if (byte != 0x03) {  // chequear esto!!!!!
        throw std::runtime_error("Error al enviar la información");
    }

    uint16_t name_length;
    socket.recvall(&name_length, sizeof(uint16_t), &was_closed);
    if (was_closed)
        throw LibError(errno, "socket closed");

    name_length = ntohs(name_length);

    std::vector<char> buffer(name_length);
    socket.recvall(buffer.data(), name_length, &was_closed);
    if (was_closed)
        throw LibError(errno, "socket closed");

    std::string player_name(buffer.begin(), buffer.end());

    uint8_t box_id;
    socket.recvall(&box_id, sizeof(box_id), &was_closed);
    if (was_closed)
        throw LibError(errno, "socket closed");

    return std::make_tuple(player_name, box_id);
}
