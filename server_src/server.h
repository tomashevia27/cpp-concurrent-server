#ifndef SERVER_H
#define SERVER_H

#include <string>
#include <tuple>

// #include "server_protocol.h"
#include "../common_src/listThreadSafe.h"
#include "../common_src/queue.h"
#include "../common_src/socket.h"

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
    explicit Server(const std::string& servname);
    void wait_disconnection();
    ~Server();
};

#endif  // SERVER_H
