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

void ProtocoloCliente::recibirMensajes(int n) {
    bool was_closed = false;
    while (conexionAbierta() && n > 0) {

        char byte;
        int r = skt.recvall(&byte, sizeof(char), &was_closed);
        if (r != sizeof(char) || byte != 0x06 || was_closed) {
            std::cerr << "Error: conexión cerrada o fallo en la recepción del header." << std::endl;
            break;
        }

        r = skt.recvall(&byte, sizeof(char), &was_closed);
        if (r != sizeof(char) || was_closed) {
            std::cerr << "Error: conexión cerrada o fallo en la recepción del header." << std::endl;
            break;
        }

        if (byte == 0x04) {
            uint16_t name_length;
            r = skt.recvall((char*)(&name_length), sizeof(name_length), &was_closed);
            if (r != sizeof(name_length) || was_closed) {
                std::cerr << "Error: fallo en la recepción de la longitud del nombre." << std::endl;
                break;
            }
            name_length = ntohs(name_length);

            std::vector<char> player_name(name_length);
            r = skt.recvall(player_name.data(), name_length, &was_closed);
            if (r != name_length || was_closed) {
                std::cerr << "Error: fallo en la recepción del nombre del jugador." << std::endl;
                break;
            }

            char reward_id;
            r = skt.recvall(&reward_id, sizeof(reward_id), &was_closed);
            if (r != sizeof(reward_id) || was_closed) {
                std::cerr << "Error: fallo en la recepción del ID de recompensa." << std::endl;
                break;
            }

            std::string weapon_name = getWeaponName(reward_id);

            std::cout << std::string(player_name.begin(), player_name.end()) << " picked up a "
                      << weapon_name << std::endl;

        } else if (byte == 0x05) {
            std::cout << "A new box has appeared" << std::endl;
        } else {
            std::cerr << "Error: tipo de mensaje desconocido." << std::endl;
        }
        n--;
    }
}

bool ProtocoloCliente::conexionAbierta() { return !was_closed; }

void ProtocoloCliente::cerrarConexion() { was_closed = true; }
