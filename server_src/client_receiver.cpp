#include "client_receiver.h"

#include "../common_src/exceptions.h"
#include "../common_src/liberror.h"

#include "client.h"
#include "server_protocol.h"

Receiver::Receiver(Socket& socket, Queue<std::tuple<std::string, uint8_t>>& client_commands_queue):
        skt_client(socket), client_commands_queue(client_commands_queue) {}

// void Receiver::run() {
//     while (_keep_running) {
//         std::tuple<std::string, uint8_t> comando_recibido =
//         ServerProtocol::receiveData(skt_client); client_commands_queue.push(comando_recibido);
//     }
// }

void Receiver::run() {
    try {
        while (_keep_running) {
            std::tuple<std::string, uint8_t> comando_recibido =
                    ServerProtocol::receiveData(skt_client);
            client_commands_queue.push(comando_recibido);
        }
    } catch (const LibError&) {
        _is_alive = false;
    }
    // /*catch (const std::exception& e) {
    // std::cerr << "Error en Receiver: " << e.what() << std::endl;
    // client.kill();  // Manejo de error genérico.
    //}
}

Receiver::~Receiver() {}
