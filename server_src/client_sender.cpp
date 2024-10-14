#include "client_sender.h"

#include "server_protocol.h"

Sender::Sender(Socket& skt, Queue<Message, std::deque<Message>>& queue_server_msg):
        skt_client(skt), queue_server_msg(queue_server_msg) {}

// void Sender::run() {
//     while (_keep_running) {
//         try {
//             std::string message = queue_server_msg.pop();
//             if (message == "A new box has appeared") {
//                 ServerProtocol::sendNewBox(skt_client);
//             } else {
//                 ServerProtocol::sendReward(skt_client, message);
//             }
//         } catch (const ClosedQueue&) {
//             Thread::stop();
//         }
//     }
// }

void Sender::run() {
    while (_keep_running) {
        try {
            Message message = queue_server_msg.pop();
            if (message.get_type() == BOX_APPEARED) {
                ServerProtocol::sendNewBox(skt_client);
            } else {
                ServerProtocol::sendReward(skt_client, message);
            }
        } catch (const ClosedQueue&) {
            Thread::stop();
        }
    }
}

Sender::~Sender() = default;
