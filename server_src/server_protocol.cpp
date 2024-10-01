#include "server_protocol.h"
#include <arpa/inet.h>
#include <stdexcept>

void ServerProtocol::sendByte(Socket& socket, const unsigned char byte) {
    bool was_closed = false;
    int bytes_enviados = socket.sendsome(&byte, sizeof(byte), &was_closed);
    if (bytes_enviados <= 0)
        throw std::runtime_error("Error al enviar la información");
}

void ServerProtocol::sendString(Socket& socket, const std::string& command) {
    bool was_closed = false;
    
    uint16_t string_length = htons(uint16_t(command.size()));
    int bytes_enviados = socket.sendall((const void*)(&string_length), sizeof(uint16_t), &was_closed);
    if (bytes_enviados <= 0)
        throw std::runtime_error("Error al enviar la información");

    bytes_enviados = socket.sendall(command.data(), command.size(), &was_closed);
    if (bytes_enviados <= 0)
        throw std::runtime_error("Error al enviar la información");
}

void ServerProtocol::sendReward(Socket& socket, const std::string& message) {
    sendByte(socket, 0x06);
    sendByte(socket, 0x04);
    
    size_t pos = message.find(" picked up a ");
    
    std::string player_name = message.substr(0, pos);

    std::string reward_str = message.substr(pos + 13); // " picked up a " tiene 13 caracteres
    uint8_t reward_id = (uint8_t)(std::stoi(reward_str));

    sendString(socket, player_name);

    sendByte(socket, reward_id);
}

void ServerProtocol::sendNewBox(Socket& socket) {
    sendByte(socket, 0x06);  
    sendByte(socket, 0x05);  
}


std::tuple<std::string, uint8_t> ServerProtocol::receiveData(Socket& socket) {
    char byte;
    bool was_closed = false;

    int bytes_received = socket.recvsome(&byte, 1, &was_closed);
    if (bytes_received <= 0 || was_closed || byte != 0x03) {
        throw std::runtime_error("Error al enviar la información");
    }

    uint16_t name_length;
    bytes_received = socket.recvall((char*)(&name_length), sizeof(uint16_t), &was_closed);
    if (bytes_received <= 0 || was_closed) {
        throw std::runtime_error("Error al enviar la información");
    }

    name_length = ntohs(name_length);

    std::string player_name;
    bytes_received = socket.recvall(&player_name, name_length, &was_closed);
    if (bytes_received <= 0 || was_closed) {
        throw std::runtime_error("Error al enviar la información");
    }

    uint8_t box_id;
    bytes_received = socket.recvsome((char*)(&box_id), sizeof(box_id), &was_closed);
    if (bytes_received <= 0 || was_closed) {
        throw std::runtime_error("Error al enviar la información");
    }

    return std::make_tuple(player_name, box_id);
}