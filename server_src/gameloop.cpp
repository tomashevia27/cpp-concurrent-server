#include "gameloop.h"
#include <iostream>
#include <chrono>
#include <string>

Gameloop::Gameloop(Queue<std::tuple<std::string, uint8_t>>& client_commands_queue, ThreadSafeList<Client*>& clients)
    : client_commands_queue(client_commands_queue), clients(clients){
        initializeBoxes();
}

void Gameloop::initializeBoxes() {
    boxes.push_back({0x10, "Bazooka", 15, 0, true});
    boxes.push_back({0x11, "Chainsaw", 5, 0, true});
    boxes.push_back({0x12, "Death ray", 20, 0, true});
    boxes.push_back({0x13, "Shotgun", 10, 0, true});
}

void Gameloop::processClientCommands() {
    std::tuple<std::string, uint8_t> command;
    while (client_commands_queue.try_pop(command)) { // No bloquea si la cola está vacía
        std::string nombre_jugador = std::get<0>(command);  // Extrae el primer elemento (string)
        uint8_t box_id = std::get<1>(command); 
        
        auto& box = boxes[box_id - 0x10];
        if (box.available) {
            box.available = false;                  
            box.remaining_ticks = box.respawn_time; // Iniciar tiempo de reaparición
            
            std::string mensaje = nombre_jugador + " picked up a " + box.item;
            std::cout << mensaje << std::endl;
            sendMessageToAllClients(mensaje);
        } /*else { // este else no va creo
            sendMessageToAllClients(mensaje);
        }*/
    }
}

void Gameloop::updateBoxes() {
    for (auto& box : boxes) {
        if (!box.available) { // Si la caja no está disponible, reducimos el tiempo restante
            box.remaining_ticks--;
            if (box.remaining_ticks <= 0) {
                box.available = true;  // La caja reaparece
                
                std::string mensaje = "A new box has appeared";
                std::cout << mensaje << std::endl;
                sendMessageToAllClients(mensaje);
            }
        }
    }
}

void Gameloop::sendMessageToAllClients(const std::string& message) {
    clients.for_each([&message](Client* client) {
        client->getQueueServerMsg().push(message);
    });
}

void Gameloop::run(){
    while (_keep_running) {
        processClientCommands();
        updateBoxes();

        std::this_thread::sleep_for(std::chrono::milliseconds(200)); // Control del tiempo (5 iteraciones por segundo)
    }
}