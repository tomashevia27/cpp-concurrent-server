#ifndef CLIENT_H
#define CLIENT_H

#include <deque>
#include <mutex>
#include <string>
#include <tuple>
#include <utility>

#include "../common_src/message.h"
#include "../common_src/queue.h"
#include "../common_src/socket.h"

#include "client_receiver.h"
#include "client_sender.h"

class Client {
private:
    Socket skt_client;
    Queue<Message, std::deque<Message>> queue_server_msg;
    Queue<std::tuple<std::string, uint8_t>>& client_commands_queue;
    Receiver receiver;
    Sender sender;

public:
    // Se construye el cliente, recibiendo el socket (y tomandolo como propio) y la
    // client_commands_queue Se inicializaran tanto la queue_server_msg, como los hilos Receiver y
    // Sender, que seran lanzados.
    Client(Socket&& skt, Queue<std::tuple<std::string, uint8_t>>& client_commands_queue);

    // Pushea un message a la queue_server_msg
    void pushMessage(const Message& message);
    // devuelve true si alguno de los hilos receiver o sender estan muertos.
    bool is_dead();

    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;

    // frena los hilos receiver y sender (si siguen vivos),
    // cierra la queue_server_msg y el skt_client
    // y espera a que finalicen tanto el receiver como el sender
    ~Client();
};

#endif  // CLIENT_H
