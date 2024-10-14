#include "server.h"

#include <vector>

#include <sys/socket.h>

#include "../common_src/queue.h"

#include "acceptor.h"

Server::Server(const std::string& servname):
        socket(servname.c_str()),
        acceptor(socket, clients, client_commands_queue),
        gameloop(client_commands_queue, clients) {
    acceptor.start();
    gameloop.start();
}

void Server::wait_disconnection() {
    std::string input;
    std::getline(std::cin, input);
    while (input != "q") {
        std::getline(std::cin, input);
    }

    //    do {   con esto tiraba error!
    //        std::getline(std::cin, input); // deberia chequear error???
    //    } while (input != "q");
}

Server::~Server() {
    socket.shutdown(SHUT_RDWR);  // al cerrar el socket, el Acceptor catchea la excepcion y se
                                 // encarga de terminar todo.
    gameloop.stop();
    acceptor.join();
    gameloop.join();
}
