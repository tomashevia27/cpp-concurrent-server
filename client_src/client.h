#ifndef CLIENT_H
#define CLIENT_H

#include <string>

#include "client_protocol.h"

class Cliente {
private:
    ProtocoloCliente protocolo;

public:
    // Construye al cliente y al ProtocoloCliente
    // Recibe el mensaje de bienvenida del servidor, si es que logro conectarse.
    // Si no logra conectarse lanza una excepción. Lo mismo si el mensaje de bienvenida no se
    // recibe. Imprime el mensaje de bienvenida si es recibido correctamente.
    Cliente(const std::string& hostname, const std::string& servname);

    // Comienza el proceso donde el usuario realizara las compras.
    // Se le pide al usuario la orden de compra, y se imprime el inventario del usuario.
    // Si se ingresa "q", se cierra la conexion.
    void run();
};

#endif
