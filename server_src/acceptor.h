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

    void reap_dead();
    // void shutdown();

public:
    Acceptor(Socket& server_socket, ThreadSafeClientList& clients,
             Queue<std::tuple<std::string, uint8_t>>& client_commands_queue);

    void run() override;
};

#endif  // ACCEPTOR_H
