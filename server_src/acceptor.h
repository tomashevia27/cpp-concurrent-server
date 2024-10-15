#ifndef ACCEPTOR_H
#define ACCEPTOR_H

#include <iostream>
#include <list>
#include <string>
#include <tuple>
#include <utility>

#include "../common_src/socket.h"
#include "../common_src/thread.h"

#include "client.h"
#include "threadSafeClientsList.h"

class Acceptor: public Thread {
private:
    Socket& server_socket;
    ThreadSafeClientList& clients;
    Queue<std::tuple<std::string, uint8_t>>& client_commands_queue;


public:
    // Construye el Acceptor, recibiendo las referencias del socket, la lista de clientes y la
    // client_commands_queue
    Acceptor(Socket& server_socket, ThreadSafeClientList& clients,
             Queue<std::tuple<std::string, uint8_t>>& client_commands_queue);

    // Se encarga de toda la logica del Aceptador, donde espera nuevas conexiones, inicializa los
    // clientes y los agrega a la lista clients tambien se encarga de ir eliminando de la lista los
    // clientes muertos. quedara bloqueado siempre esperando nuevas conexiones. Si el server_socket
    // se cierra, se catcheara la excepcion, liberando y limpiando la lista clients evitando leaks
    // de memoria, luego se saldra del scope del metodo destruyendo asi el acceptor
    void run() override;
};

#endif  // ACCEPTOR_H
