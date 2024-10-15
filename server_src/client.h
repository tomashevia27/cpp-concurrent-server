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
    // cppcheck-suppress unusedStructMember
    bool dead;

public:
    Client(Socket&& skt, Queue<std::tuple<std::string, uint8_t>>& client_commands_queue);

    void pushMessage(const Message& message);
    bool is_dead();

    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;

    ~Client();
};

#endif  // CLIENT_H
