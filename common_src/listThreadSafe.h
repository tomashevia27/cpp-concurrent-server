#ifndef THREAD_SAFE_LIST_H
#define THREAD_SAFE_LIST_H

#include <list>
#include <mutex>

template <typename T>
class ThreadSafeList {
private:
    std::list<T> list;
    mutable std::mutex mtx;  // Mutex para proteger el acceso a la lista

public:
    // Agregar un cliente a la lista
    void add(const T& client) {
        std::lock_guard<std::mutex> lock(mtx);
        list.push_back(client);
    }

    // Eliminar un cliente de la lista usando un predicado
    template <typename Predicate>
    void remove_if(Predicate pred) {
        std::lock_guard<std::mutex> lock(mtx);
        list.remove_if(pred);
    }

    // Iterar sobre la lista de manera thread-safe
    template <typename Function>
    void for_each(Function func) const {
        std::lock_guard<std::mutex> lock(mtx);
        for (const auto& client : list) {
            func(client);
        }
    }

    // Obtener el tamaño de la lista de manera thread-safe
    size_t size() const {
        std::lock_guard<std::mutex> lock(mtx);
        return list.size();
    }

    // Limpiar la lista de manera thread-safe
    void clear() {
        std::lock_guard<std::mutex> lock(mtx);
        list.clear();
    }

        // Métodos para obtener iteradores
    typename std::list<T>::iterator begin() {
        return list.begin();
    }

    typename std::list<T>::iterator end() {
        return list.end();
    }

    typename std::list<T>::const_iterator begin() const {
        return list.begin();
    }

    typename std::list<T>::const_iterator end() const {
        return list.end();
    }
};
#endif //THREAD_SAFE_LIST_H
