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
    Socket skt_client;  // nose si deberia incluir el protocolo en vez del socket, y que el
                        // protocolo mismo maneje el socket ¿?
    // Queue<std::string, std::deque<std::string>> queue_server_msg;
    Queue<Message, std::deque<Message>> queue_server_msg;
    Queue<std::tuple<std::string, uint8_t>>& client_commands_queue;
    Receiver receiver;
    Sender sender;
    // cppcheck-suppress unusedStructMember
    bool dead;

public:
    Client(Socket&& skt, Queue<std::tuple<std::string, uint8_t>>& client_commands_queue);
    bool is_dead();
    // Queue<std::string, std::deque<std::string>>& getQueueServerMsg();
    void client_join();
    void kill();
    // void pushMessage(const std::string& message);
    void pushMessage(const Message& message);

    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;

    ~Client();
};

#endif  // CLIENT_H
