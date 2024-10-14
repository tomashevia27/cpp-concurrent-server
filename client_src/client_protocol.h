#ifndef CLIENT_PROTOCOL_H
#define CLIENT_PROTOCOL_H

#include <string>
#include <vector>

#include "../common_src/message.h"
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

    char recibirByte();

    std::string recibirString();

    Message recibirMensaje();

    bool conexionAbierta() const;

    void cerrarConexion();
};

#endif  // CLIENT_PROTOCOL_H
