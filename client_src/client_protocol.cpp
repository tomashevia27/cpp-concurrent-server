#include "client_protocol.h"

#include <cstdint>
#include <cstring>
#include <iostream>

#include <arpa/inet.h>

#include "../common_src/liberror.h"
#include "../common_src/socket.h"

ProtocoloCliente::ProtocoloCliente(const std::string& hostname, const std::string& servname):
        hostname(hostname), skt(hostname.c_str(), servname.c_str()), was_closed(false) {}

void ProtocoloCliente::pedirCaja(const std::string& username, int id_box) {
    std::string mensaje;

    mensaje.push_back(0x03);

    uint16_t username_size = htons(username.size());
    mensaje.append((char*)(&username_size), sizeof(username_size));

    mensaje.append(username);

    mensaje.push_back(static_cast<char>(id_box));

    int bytes_enviados = skt.sendall(mensaje.data(), mensaje.size(), &was_closed);
    if (bytes_enviados <= 0 || was_closed)
        throw LibError(errno, "socket closed");
}

std::string getWeaponName(char reward_id) {
    switch (reward_id) {
        case 0x10:
            return "Bazooka";
        case 0x11:
            return "Chainsaw";
        case 0x12:
            return "Death ray";
        case 0x13:
            return "Shotgun";
        default:
            return "";
    }
}

char ProtocoloCliente::recibirByte() {
    char byte;
    int r = skt.recvall(&byte, sizeof(byte), &was_closed);
    if (r != sizeof(byte) || was_closed) {
        std::cerr << "Error: fallo en la recepción del ID de recompensa." << std::endl;
    }
    return byte;
}

std::string ProtocoloCliente::recibirString() {
    uint16_t string_length;
    int r = skt.recvall((char*)(&string_length), sizeof(string_length), &was_closed);
    if (r != sizeof(string_length) || was_closed) {
        std::cerr << "Error: fallo en la recepción de la longitud del nombre." << std::endl;
    }
    string_length = ntohs(string_length);

    std::string buffer(string_length, '\0');
    r = skt.recvall(buffer.data(), string_length, &was_closed);
    if (r != string_length || was_closed) {  // chequear esto!!!!
        throw std::runtime_error("Error: fallo en la recepción del nombre del jugador.");
    }
    return buffer;
}

Message ProtocoloCliente::recibirMensaje() {
    char first_byte = recibirByte();
    if (first_byte != 0x06) {
        // nose si esto es correcto del todo
        throw std::runtime_error("Error: byte de inicio no válido.");
    }
    char second_byte = recibirByte();

    if (second_byte == 0x04) {
        const std::string& player_name = recibirString();
        char reward_id = recibirByte();
        std::string weapon_name = getWeaponName(reward_id);
        // esto del weapon name por ahi deberia estar dentro del mensaje?¡??

        Message received_message(player_name, weapon_name);
        return received_message;

    } else if (second_byte == 0x05) {
        Message received_message;
        return received_message;
    } else {
        // tambien chequear esto!!!!!
        throw std::runtime_error("Error: tipo de mensaje desconocido.");
    }
}

bool ProtocoloCliente::conexionAbierta() const { return !was_closed; }

void ProtocoloCliente::cerrarConexion() { was_closed = true; }
