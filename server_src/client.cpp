#include "client.h"

Client::Client(Socket&& skt, Queue<std::tuple<std::string, uint8_t>>& client_commands_queue):
        skt_client(std::move(skt)),
        queue_server_msg(),
        client_commands_queue(client_commands_queue),
        receiver(skt_client, client_commands_queue),
        sender(skt_client, queue_server_msg),
        dead(false) {
    receiver.run();
    sender.run();
}

bool Client::is_dead() { return dead; }

Queue<std::string, std::deque<std::string>>& Client::getQueueServerMsg() {
    return queue_server_msg;
}

void Client::kill() {
    receiver.stop();
    sender.stop();
    dead = true;
}

void Client::client_join() {
    receiver.join();
    sender.join();
}

Client::~Client() {
    receiver.stop();
    sender.stop();
    receiver.join();
    sender.join();
}
