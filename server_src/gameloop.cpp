#include "gameloop.h"

#include <chrono>
#include <iostream>
#include <string>

Gameloop::Gameloop(Queue<std::tuple<std::string, uint8_t>>& client_commands_queue,
                   ThreadSafeList<Client*>& clients):
        client_commands_queue(client_commands_queue), clients(clients) {
    initializeBoxes();
}

void Gameloop::initializeBoxes() {
    // chequear lo del id, raro que repita dos veces!
    boxes[1] = {"Bazooka", 15, 0, true};
    boxes[2] = {"Chainsaw", 5, 0, true};
    boxes[3] = {"Death ray", 20, 0, true};
    boxes[4] = {"Shotgun", 10, 0, true};
}

void Gameloop::sendMessageToAllClients(const Message& message) {
    for (Client* client: clients) {
        if (!client->is_dead())
            client->pushMessage(message);
    }
}

void Gameloop::processClientCommands() {
    std::tuple<std::string, uint8_t> command;
    while (client_commands_queue.try_pop(command)) {
        std::string player_name = std::get<0>(command);
        uint8_t box_id = std::get<1>(command);

        auto box = boxes.find(box_id);
        if (box != boxes.end() && box->second.available) {
            box->second.available = false;
            box->second.remaining_ticks = box->second.respawn_time;

            std::cout << player_name + " picked up a " + box->second.item << std::endl;

            Message message(player_name, box->second.item);
            sendMessageToAllClients(message);
        }
    }
}

void Gameloop::updateBoxes() {
    for (auto& [id, box]: boxes) {
        if (!box.available) {
            box.remaining_ticks--;
            if (box.remaining_ticks <= 0) {
                box.available = true;

                std::cout << "A new box has appeared" << std::endl;

                Message message;
                sendMessageToAllClients(message);
            }
        }
    }
}

void Gameloop::run() {
    while (_keep_running) {
        processClientCommands();
        updateBoxes();

        std::this_thread::sleep_for(
                std::chrono::milliseconds(200));  // Control del tiempo (5 iteraciones por segundo)
    }
}
