#ifndef CLIENT_RECEIVER_H
#define CLIENT_RECEIVER_H

#include <iostream>
#include <mutex>
#include <queue>
#include <string>
#include <tuple>

#include "../common_src/queue.h"
#include "../common_src/socket.h"
#include "../common_src/thread.h"

class Receiver: public Thread {
private:
    Socket& skt_client;
    Queue<std::tuple<std::string, uint8_t>>& client_commands_queue;

public:
    // Construye el Receiver, asignando las referencias de skt_client y client_commands_queue
    // recibidas por parámetro
    Receiver(Socket& socket, Queue<std::tuple<std::string, uint8_t>>& client_commands_queue);

    // Mientras el hilo este corriendo, recibira comandos desde el cliente mediante un protocolo
    // definido Se bloquea mientras espera recibir los comandos. Cada comando recibido lo pushea a
    // la client_commands_queue Si se cierra el socket, el Receiver se detendra.
    void run() override;

    Receiver(const Receiver&) = delete;
    Receiver& operator=(const Receiver&) = delete;
};

#endif  // CLIENT_RECEIVER_H
