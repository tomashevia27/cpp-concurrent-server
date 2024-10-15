// #ifndef THREAD_SAFE_LIST_H
// #define THREAD_SAFE_LIST_H
//
// #include <list>
// #include <mutex>
// #include <algorithm>
//
//  template <typename T>
//  class ThreadSafeList {
//  private:
//     std::list<T> list;
//     mutable std::mutex mtx;  // Mutex para proteger el acceso a la lista
//
//  public:
//     void add(const T& element) {
//         std::lock_guard<std::mutex> lock(mtx);
//         list.push_back(element);
//     }
//
//     bool remove(const T& element) {
//         std::lock_guard<std::mutex> lock(mtx);
//         auto it = std::find(list.begin(), list.end(), element);
//         if (it != list.end()) {
//             list.erase(it);
//             return true;
//         }
//         return false;
//     }
//
//     template <typename Predicate>
//     void remove_if(Predicate pred) {
//         std::lock_guard<std::mutex> lock(mtx);
//         list.remove_if(pred);
//     }
//
//     template <typename Function>
//     void for_each(Function func) const {
//         std::lock_guard<std::mutex> lock(mtx);
//         for (const auto& element: list) {
//             func(element);
//         }
//     }
//
//     size_t size() const {
//         std::lock_guard<std::mutex> lock(mtx);
//         return list.size();
//     }
//
//     void clear_and_delete() {
//         std::lock_guard<std::mutex> lock(mtx);
//         for (auto& element : list) {
//             delete element;
//         }
//         list.clear();
//     }
//
//     typename std::list<T>::iterator begin() { return list.begin(); }
//
//     typename std::list<T>::iterator end() { return list.end(); }
//
//     typename std::list<T>::const_iterator begin() const { return list.begin(); }
//
//     typename std::list<T>::const_iterator end() const { return list.end(); }
// };
// #endif  // THREAD_SAFE_LIST_H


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
        list.remove_if([](Client* client) { return client->is_dead(); });
    }

    void clear_and_delete() {
        std::lock_guard<std::mutex> lock(mtx);
        for (auto& client: list) {
            delete client;
        }
        list.clear();
    }

    void sendMessageToClients(const Message& message) {
        std::lock_guard<std::mutex> lock(mtx);
        auto it = list.begin();
        while (it != list.end()) {
            Client* client = *it;
            if (client->is_dead()) {
                it = list.erase(it);
            } else {
                client->pushMessage(message);
                ++it;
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
