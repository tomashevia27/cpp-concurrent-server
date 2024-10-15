#ifndef GAMELOOP_H
#define GAMELOOP_H

#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

#include "../common_src/message.h"
#include "../common_src/queue.h"
#include "../common_src/thread.h"

#include "client.h"
#include "threadSafeClientsList.h"

struct Box {
    // cppcheck-suppress unusedStructMember
    std::string item;
    // cppcheck-suppress unusedStructMember
    uint8_t reward_id;
    // cppcheck-suppress unusedStructMember
    int respawn_time;
    // cppcheck-suppress unusedStructMember
    int remaining_ticks;
    // cppcheck-suppress unusedStructMember
    bool available;
};

class Gameloop: public Thread {
private:
    Queue<std::tuple<std::string, uint8_t>>& client_commands_queue;
    ThreadSafeClientList& clients;
    // cppcheck-suppress unusedStructMember
    std::vector<Box> boxes;

    // inicializa el vector de boxes con las 4 cajas necesarias para el juego
    void initializeBoxes();

    // intentara popear comandos de la queue, si no logra popear en algun momento, se sale del
    // metodo sin bloquearse los comandos obtenidos seran enviados a las queues de los clientes
    // mediante la lista clients chequeara que las boxes pedidas esten disponibles, si lo estan,
    // actualizara el estado de esa caja y enviara el mensaje a los clientes.
    void processClientCommands();

    // itera sobre las cajas y a aquellas que no estan disponibles, les resta 1 remaining_ticks
    // si alguna tiene remaining_ticks <= 0, pasara a estar disponible (available = true) y se
    // enviara el mensaje a los clientes usando la lista clients
    void updateBoxes();

public:
    // Crea el hilo Gameloop, tomando las referencias de client_commands_queue y clients
    // Inicializa el vector de boxes con las boxes necesarias
    Gameloop(Queue<std::tuple<std::string, uint8_t>>& client_commands_queue,
             ThreadSafeClientList& clients);
    // Mientras el gameloop este corriendo, toma commandos de la queue, actualiza los estados de las
    // cajas y envia mensajes a los usuarios lleva el control de la "logica del juego" no es
    // bloqueante, utiliza un sleep para realizar 5 iteraciones por segundo
    void run() override;
};

#endif  // GAMELOOP_H
