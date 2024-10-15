#ifndef SERVER_H
#define SERVER_H

#include <string>
#include <tuple>

// #include "server_protocol.h"
#include "../common_src/queue.h"
#include "../common_src/socket.h"

#include "acceptor.h"
#include "gameloop.h"
#include "threadSafeClientsList.h"

class Server {

private:
    Socket socket;
    ThreadSafeClientList clients;
    Queue<std::tuple<std::string, uint8_t>> client_commands_queue;
    Acceptor acceptor;
    Gameloop gameloop;

public:
    // Construye el server, inicializa el socket, la lista de clients y la client_commands_queue
    // Se encarga de lanzar los hilos Acceptor y Gameloop
    // En caso de que algo de esto falle, se lanzaran excepciones que deberan ser catcheadas por
    // quien llame al constructor
    explicit Server(const std::string& servname);

    // Inmediatamente despues de construir el server, se debe llamar a este metodo
    // el cual espera el ingreso del comando "q".
    // una vez ingresado "q" se desconecta al socket, provocando asi la detencion del metodo
    // acceptor y se frena el gameloop
    void wait_disconnection();

    // el destructor unicamente esperara a que terminen los hilos Acceptor y Gameloop
    ~Server();
};

#endif  // SERVER_H
