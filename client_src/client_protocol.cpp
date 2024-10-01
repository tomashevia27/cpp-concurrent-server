#include "client_protocol.h"

#include <cstdint>
#include <cstring>
#include <iostream>

#include <arpa/inet.h>

#include "../common_src/socket.h"

ProtocoloCliente::ProtocoloCliente(const std::string& hostname, const std::string& servname):
        hostname(hostname), skt(hostname.c_str(), servname.c_str()), was_closed(false) {}

int ProtocoloCliente::pedirCaja(const std::string& username, int id_box) {
    std::string mensaje;

    mensaje.push_back(0x03);

    uint16_t username_size = htons(username.size());
    mensaje.append((char*)(&username_size), sizeof(username_size));
    
    mensaje.append(username);

    mensaje.push_back(static_cast<char>(id_box));

    skt.sendall(&mensaje,mensaje.size(),&was_closed);
    // ver como manejar aca ---------------------------------------------
    return 0; //¿?
}

bool ProtocoloCliente::conexionAbierta() { return !was_closed; }

void ProtocoloCliente::cerrarConexion() { was_closed = true; }
