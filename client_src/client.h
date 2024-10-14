#ifndef CLIENT_H
#define CLIENT_H

#include <string>

#include "client_protocol.h"

class Cliente {
private:
    ProtocoloCliente protocolo;

    void enviarMensaje(const std::string& user_name, const std::string& user_input);
    void recibirMensajes(const std::string& user_input);

public:
    // Construye al cliente y al ProtocoloCliente
    // Recibe el mensaje de bienvenida del servidor, si es que logro conectarse.
    // Si no logra conectarse lanza una excepción. Lo mismo si el mensaje de bienvenida no se
    // recibe. Imprime el mensaje de bienvenida si es recibido correctamente.
    Cliente(const std::string& hostname, const std::string& servname);

    // Comienza el proceso donde el usuario realizara las compras.
    // Se le pide al usuario la orden de compra, y se imprime el inventario del usuario.
    void run();
};

#endif
