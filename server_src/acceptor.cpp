#include "acceptor.h"

#include <sys/socket.h>

#include "../common_src/liberror.h"

Acceptor::Acceptor(Socket& server_socket, ThreadSafeList<Client*>& clients,
                   Queue<std::tuple<std::string, uint8_t>>& client_commands_queue):
        server_socket(server_socket),
        clients(clients),
        client_commands_queue(client_commands_queue) {}

void Acceptor::run() {
    try {
        while (_keep_running) {
            Socket skt(server_socket.accept());

            Client* client = new Client(std::move(skt), client_commands_queue);
            clients.add(client);

            reap_dead();
        }
    } catch (LibError& le) {
        reap_dead();
        shutdown();
    } catch (std::exception& e) {
        std::cerr << "Error en Acceptor: " << e.what() << std::endl;
    }
    shutdown();  // ¿? llega en algun momento a aca ¿?
}

void Acceptor::reap_dead() {
    clients.remove_if([](Client* client) {
        if (client->is_dead()) {
            delete client;  // Eliminar cliente
            return true;
        }
        return false;
    });
}

void Acceptor::shutdown() {
    for (auto& c: clients) {
        c->kill();
        c->client_join();
    }
    clients.clear();
}
