#ifndef CLIENT_SENDER_H
#define CLIENT_SENDER_H

#include <deque>
#include <string>

#include "../common_src/message.h"
#include "../common_src/queue.h"
#include "../common_src/socket.h"
#include "../common_src/thread.h"

class Sender: public Thread {
private:
    Socket& skt_client;
    Queue<Message, std::deque<Message>>& queue_server_msg;

public:
    // Construye el Sender, asignando las referencias de skt_client y queue_server_msg recibidas por
    // parámetro
    Sender(Socket& skt, Queue<Message, std::deque<Message>>& queue_server_msg);

    // Mientras el metodo este corriendo, se popean mensajes de la queue_server_msg,
    // los mensajes se enviaran hacia el cliente a traves del protocolo
    // si la queue fue cerrada, el hilo se detendra
    void run() override;

    Sender(const Sender&) = delete;
    Sender& operator=(const Sender&) = delete;
};

#endif  // CLIENT_SENDER_H
