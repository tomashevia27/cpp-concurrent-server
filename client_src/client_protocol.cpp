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
    mensaje.push_back((char)id_box);

    skt.sendall(mensaje.data(), mensaje.size(), &was_closed);
    if (was_closed)
        throw LibError(errno, "socket closed");
}

char ProtocoloCliente::recibirByte() {
    char byte;
    skt.recvall(&byte, sizeof(byte), &was_closed);
    if (was_closed) {
        throw LibError(errno, "Error: fallo en la recepción del byte.");
    }
    return byte;
}

std::string ProtocoloCliente::recibirString() {
    uint16_t string_length;
    skt.recvall((char*)(&string_length), sizeof(string_length), &was_closed);
    if (was_closed) {
        throw LibError(errno, "Error: fallo en la recepción de la longitud del nombre.");
    }
    string_length = ntohs(string_length);

    std::string buffer(string_length, '\0');
    skt.recvall(buffer.data(), string_length, &was_closed);
    if (was_closed) {
        throw LibError(errno, "Error: fallo en la recepción del nombre del jugador.");
    }
    return buffer;
}

Message ProtocoloCliente::recibirMensaje() {
    char first_byte = recibirByte();
    if (first_byte != 0x06) {
        throw std::runtime_error("Error: byte de inicio no válido.");
    }
    char second_byte = recibirByte();

    if (second_byte == 0x04) {
        const std::string& player_name = recibirString();
        char reward_id = recibirByte();
        return Message(player_name, reward_id);
    } else if (second_byte == 0x05) {
        return Message();
    } else {
        throw std::runtime_error("Error: tipo de mensaje desconocido.");
    }
}

bool ProtocoloCliente::conexionAbierta() const { return !was_closed; }

void ProtocoloCliente::cerrarConexion() { was_closed = true; }
