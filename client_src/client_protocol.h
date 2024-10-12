#ifndef CLIENT_PROTOCOL_H
#define CLIENT_PROTOCOL_H

#include <string>
#include <vector>

#include "../common_src/socket.h"

class ProtocoloCliente {
private:
    // cppcheck-suppress unusedStructMember
    const std::string hostname;
    Socket skt;
    // cppcheck-suppress unusedStructMember
    bool was_closed;

public:
    ProtocoloCliente(const std::string& hostname, const std::string& servname);

    void pedirCaja(const std::string& username, int id_box);

    void recibirMensajes(int n);

    bool conexionAbierta();

    void cerrarConexion();
};

#endif
