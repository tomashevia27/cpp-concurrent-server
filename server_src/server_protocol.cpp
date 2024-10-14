#include "server_protocol.h"

#include <stdexcept>
#include <unordered_map>
#include <vector>

#include <arpa/inet.h>

#include "../common_src/liberror.h"

void ServerProtocol::sendByte(Socket& socket, const unsigned char byte) {
    bool was_closed = false;
    int bytes_enviados = socket.sendall(&byte, sizeof(byte), &was_closed);
    if (bytes_enviados <= 0)
        throw std::runtime_error("Error al enviar la información");
}

void ServerProtocol::sendString(Socket& socket, const std::string& command) {
    bool was_closed = false;

    uint16_t string_length = htons(uint16_t(command.size()));
    int bytes_enviados = socket.sendall(&string_length, sizeof(uint16_t), &was_closed);
    if (bytes_enviados <= 0)
        throw std::runtime_error("Error al enviar la información");

    bytes_enviados = socket.sendall(command.data(), command.size(), &was_closed);
    if (bytes_enviados <= 0)
        throw std::runtime_error("Error al enviar la información");
}

// void ServerProtocol::sendReward(Socket& socket, const std::string& message) {
//     sendByte(socket, 0x06);
//     sendByte(socket, 0x04);
//
//     size_t pos = message.find(" picked up a ");
//
//     // OTRA OPCION PARA POS, con excepcion!
////    size_t pos = message.find(" picked up a ");
////
////    if (pos == std::string::npos) {
////        throw std::invalid_argument("Formato incorrecto: no se encontró 'picked up a' en el
/// mensaje."); /    }
//
//    std::string player_name = message.substr(0, pos);
//
//    std::string reward_str = message.substr(pos + 13);  // " picked up a " tiene 13 caracteres
//    uint8_t reward_id = (uint8_t)(std::stoi(reward_str));
//
//    sendString(socket, player_name);
//
//    sendByte(socket, reward_id);
//}


// ESTA ES UNA IMPLEMENTACION MEDIO AGARRADA DE LOS PELOS
// ESTARIA BUENO USAR UNA CLASE PARA EL MENSAJE QUE TENGA LA DATA EN VEZ DE UN STRING
std::unordered_map<std::string, uint8_t> reward_map = {
        {"Bazooka", 0x10}, {"Chainsaw", 0x11}, {"Death ray", 0x12}, {"Shotgun", 0x13}};

// void ServerProtocol::sendReward(Socket& socket, const std::string& message) {
//     sendByte(socket, 0x06);
//     sendByte(socket, 0x04);
//
//     size_t pos = message.find(" picked up a ");
//     if (pos == std::string::npos) {
//         throw std::invalid_argument(
//                 "Formato incorrecto: no se encontró 'picked up a' en el mensaje.");
//     }
//
//     std::string player_name = message.substr(0, pos);
//     std::string reward_name = message.substr(pos + 13);  // " picked up a " tiene 13 caracteres
//
//     // Buscar el reward_id en el mapa
//     auto it = reward_map.find(reward_name);
//     if (it == reward_map.end()) {
//         throw std::invalid_argument("El nombre del arma no tiene un reward_id asociado.");
//     }
//     uint8_t reward_id = it->second;
//
//     sendString(socket, player_name);
//     sendByte(socket, reward_id);
// }

void ServerProtocol::sendReward(Socket& socket, const Message& message) {
    sendByte(socket, 0x06);
    sendByte(socket, 0x04);

    const std::string& player_name = message.get_player_name();
    const std::string& reward_name = message.get_reward_name();

    // Buscar el reward_id en el mapa
    auto it = reward_map.find(reward_name);
    if (it == reward_map.end()) {
        throw std::invalid_argument("El nombre del arma no tiene un reward_id asociado.");
    }
    uint8_t reward_id = it->second;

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

    int bytes_received = socket.recvall(&byte, 1, &was_closed);
    if (bytes_received <= 0 && was_closed)
        throw LibError(errno, "socket closed");
    if (byte != 0x03) {  // chequear esto!!!!!
        throw std::runtime_error("Error al enviar la información");
    }

    uint16_t name_length;
    bytes_received = socket.recvall(&name_length, sizeof(uint16_t), &was_closed);
    if (bytes_received <= 0 && was_closed)
        throw LibError(errno, "socket closed");

    name_length = ntohs(name_length);

    std::vector<char> buffer(name_length);
    bytes_received = socket.recvall(buffer.data(), name_length, &was_closed);
    if (bytes_received <= 0 && was_closed)
        throw LibError(errno, "socket closed");

    std::string player_name(buffer.begin(), buffer.end());

    uint8_t box_id;
    bytes_received = socket.recvall(&box_id, sizeof(box_id), &was_closed);
    if (bytes_received <= 0 && was_closed)
        throw LibError(errno, "socket closed");

    return std::make_tuple(player_name, box_id);
}
