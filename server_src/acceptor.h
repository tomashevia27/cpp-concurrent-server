#ifndef ACCEPTOR_H
#define ACCEPTOR_H

#include <list>
#include <iostream>
#include "../common_src/thread.h"
#include "../common_src/socket.h"
#include "../common_src/listThreadSafe.h"
#include "client.h" 

class Acceptor : public Thread {
private:
    Socket& server_socket;
    ThreadSafeList<Client*>& clients;
    Queue<std::tuple<std::string, uint8_t>>& client_commands_queue;
    bool _keep_running;

public:
    Acceptor(Socket& server_socket, ThreadSafeList<Client*>& clients, Queue<std::tuple<std::string, uint8_t>>& client_commands_queue);

    void run() override;

    void reap_dead();  // podria ser privada ¿?

    void shutdown();   // podria ser privada ¿?

    void stop();
};

#endif //ACCEPTOR_H
