#ifndef CLIENT_H
#define CLIENT_H

#include <string>

#include "client_protocol.h"

class Cliente {
private:
    ProtocoloCliente protocolo;

    // Se enviara al servidor el pedido de compra del usuario, mediante el uso del protocolo.
    // Si el id ingresado no esta en el rango [1,4], no se realizara el envio.
    void enviarMensaje(const std::string& user_name, const std::string& user_input);

    // recibe n mensajes pedidos por el usuario y los muestra por pantalla.
    void recibirMensajes(const std::string& user_input);

public:
    // Construye al cliente y al ProtocoloCliente, realizando la conexión con el servidor.
    // Si no logra conectarse lanzara una excepción.
    Cliente(const std::string& hostname, const std::string& servname);

    // Se le pide al usuario que ingrese su nombre y luego los comandos esperados.
    // El cliente tendra 3 opciones de comandos:
    //      - "Exit" cerrara la conexion con el servidor
    //      - "Pickup n" enviara la orden al servidor para tomar la caja con el id n
    //      - "Read n" leera n mensajes recibidos del servidor, se quedara bloqueado hasta recibir
    //      los n mensajes
    // Ante cualquier excepcion lanzada, esta no sera catcheada en el metodo, se le deja esa
    // responsabilidad a quien llame al metodo.
    void run();
};

#endif
