#include "acceptor.h"

#include <sys/socket.h>

#include "../common_src/liberror.h"

Acceptor::Acceptor(Socket& server_socket, ThreadSafeClientList& clients,
                   Queue<std::tuple<std::string, uint8_t>>& client_commands_queue):
        server_socket(server_socket),
        clients(clients),
        client_commands_queue(client_commands_queue) {}

void Acceptor::run() {
    try {
        while (_keep_running) {
            Socket skt(server_socket.accept());

            auto* client = new Client(std::move(skt), client_commands_queue);
            clients.add(client);

            clients.remove_dead_clients();
        }
    } catch (LibError& le) {
        clients.clear_and_delete();
        return;
    } catch (std::exception& e) {
        std::cerr << "Error en Acceptor: " << e.what() << std::endl;
    }
    clients.clear_and_delete();  // ¿? llega en algun momento a aca ¿?
}
