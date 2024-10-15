#include "client_sender.h"

#include "server_protocol.h"

Sender::Sender(Socket& skt, Queue<Message, std::deque<Message>>& queue_server_msg):
        skt_client(skt), queue_server_msg(queue_server_msg) {}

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
        } catch (const std::exception& e) {
            std::cerr << "Error en Sender: " << e.what()
                      << std::endl;  // Captura y muestra errores desconocidos
        }
    }
}
