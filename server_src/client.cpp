#include "client.h"

#include <sys/socket.h>

Client::Client(Socket&& skt, Queue<std::tuple<std::string, uint8_t>>& client_commands_queue):
        skt_client(std::move(skt)),
        client_commands_queue(client_commands_queue),
        receiver(skt_client, client_commands_queue),
        sender(skt_client, queue_server_msg),
        dead(false) {
    receiver.start();
    sender.start();
}

// void Client::pushMessage(const std::string& message) { queue_server_msg.push(message); }
void Client::pushMessage(const Message& message) { queue_server_msg.push(message); }

void Client::kill() {
    if (receiver.is_alive())
        receiver.stop();
    if (sender.is_alive())
        sender.stop();
    queue_server_msg.close();
    skt_client.shutdown(SHUT_RDWR);
    dead = true;
}

bool Client::is_dead() {
    if (!dead && !receiver.is_alive())
        kill();
    return dead;
}

void Client::client_join() {
    receiver.join();
    sender.join();
}

Client::~Client() {
    if (receiver.is_alive())
        receiver.stop();
    if (sender.is_alive())
        sender.stop();
    receiver.join();
    sender.join();
}
