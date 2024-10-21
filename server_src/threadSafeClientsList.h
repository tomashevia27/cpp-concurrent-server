#ifndef THREAD_SAFE_CLIENT_LIST_H
#define THREAD_SAFE_CLIENT_LIST_H

#include <algorithm>
#include <list>
#include <mutex>

#include "client.h"

class ThreadSafeClientList {
private:
    std::list<Client*> list;
    mutable std::mutex mtx;  // Mutex para proteger el acceso a la lista

public:
    void add(Client* client) {
        std::lock_guard<std::mutex> lock(mtx);
        list.push_back(client);
    }

    bool remove(Client* client) {
        std::lock_guard<std::mutex> lock(mtx);
        auto it = std::find(list.begin(), list.end(), client);
        if (it != list.end()) {
            list.erase(it);
            return true;
        }
        return false;
    }

    void remove_dead_clients() {
        std::lock_guard<std::mutex> lock(mtx);
        // No estas haciendo join
        list.remove_if([](Client* client) { return client->is_dead(); });
    }

    void clear_and_delete() {
        std::lock_guard<std::mutex> lock(mtx);
        for (auto& client: list) {
            // No estas haciendo ni el stop/kill ni el join
            delete client;
        }
        list.clear();
    }

    void sendMessageToClients(const Message& message) {
        std::lock_guard<std::mutex> lock(mtx);
        for (Client* client: list) {
            if (!client->is_dead()) {
                client->pushMessage(message);
            }
        }
    }

    template <typename Function>
    void for_each(Function func) const {
        std::lock_guard<std::mutex> lock(mtx);
        for (const auto& client: list) {
            func(client);
        }
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mtx);
        return list.size();
    }
};
#endif  // THREAD_SAFE_CLIENT_LIST_H
