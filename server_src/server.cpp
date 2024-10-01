#include "server.h"
#include "acceptor.h"
#include "../common_src/queue.h"


#include <vector>

Server::Server(const std::string& servname) 
    : socket(servname.c_str()),
      acceptor(socket, clients, client_commands_queue),
      gameloop(client_commands_queue, clients){
        acceptor.run();
        gameloop.run();
}

Server::~Server() {
    acceptor.stop();
    gameloop.stop();
    acceptor.join();
    gameloop.join();
}
