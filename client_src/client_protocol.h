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

    // Recibe un byte desde el socket
    char recibirByte();
    // Recibe un string desde el socket
    std::string recibirString();

public:
    // Se contruye el ProtocoloCliente, se inicializa tambien el socket, esperando una conexión con
    // el servidor. en caso de no poder conectarse, lanzara una excepción.
    ProtocoloCliente(const std::string& hostname, const std::string& servname);

    // Se recibe por parametro el username y el id_box que pide el usuario y se realiza el envio del
    // pedido hacia el servidor El formato del mensaje es "0x03 <player-name> <box-id>" siendo
    // <player-name> un entero de dos bytes en big endian con el largo del nombre, seguido del
    // nombre del jugador, y <box-id> un byte con el id de la caja a recoger. en caso de cerrarse el
    // socket, se lanza una excepción del tipo LibError
    void pedirCaja(const std::string& username, int id_box);

    // Se encarga de recibir un mensaje proveniente del servidor.
    // el mensaje puede ser tanto del tipo BOX_APPEARED como de BOX_PICKED
    // se encarga de inicializar el mensaje y devolverlo correctamente
    // en caso de no recibir el formato esperado, lanzara una excepcion que debera ser catcheada por
    // el metodo que lo llama
    Message recibirMensaje();

    // Basicamente devuelve si la conexion esta abierta o no
    bool conexionAbierta() const;

    // cierra la conexión poniendo was_closed en true
    void cerrarConexion();
};

#endif  // CLIENT_PROTOCOL_H
