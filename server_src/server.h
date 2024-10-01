#ifndef SERVER_H
#define SERVER_H

#include <string>

//#include "server_protocol.h"
#include "../common_src/socket.h"
#include "../common_src/queue.h"
#include "../common_src/listThreadSafe.h"
#include "acceptor.h"
#include "gameloop.h"

class Server {

private:
    Socket socket;
    ThreadSafeList<Client*> clients;
    Queue<std::tuple<std::string, uint8_t>> client_commands_queue;
    Acceptor acceptor;
    Gameloop gameloop;

public:
    // Construye el server.
    explicit Server(const std::string& servname);

    ~Server();
};

#endif //SERVER_H
