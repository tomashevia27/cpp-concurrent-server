#include "gameloop.h"

#include <chrono>
#include <iostream>
#include <string>

Gameloop::Gameloop(Queue<std::tuple<std::string, uint8_t>>& client_commands_queue,
                   ThreadSafeClientList& clients):
        client_commands_queue(client_commands_queue), clients(clients) {
    initializeBoxes();
}

void Gameloop::initializeBoxes() {
    boxes = {{"Bazooka", 0x10, 15, 0, true},
             {"Chainsaw", 0x11, 5, 0, true},
             {"Death ray", 0x12, 20, 0, true},
             {"Shotgun", 0x13, 10, 0, true}};
}

void Gameloop::processClientCommands() {
    std::tuple<std::string, uint8_t> command;
    while (client_commands_queue.try_pop(command)) {
        std::string player_name = std::get<0>(command);
        uint8_t box_id = std::get<1>(command);

        auto& box = boxes[box_id - 1];

        if (box.available) {
            box.available = false;
            box.remaining_ticks = box.respawn_time;

            std::cout << player_name + " picked up a " + box.item << std::endl;

            Message message(BOX_PICKED, player_name, box.reward_id);
            clients.sendMessageToClients(message);
        }
    }
}

void Gameloop::updateBoxes() {
    for (auto& box: boxes) {
        if (!box.available) {
            box.remaining_ticks--;
            if (box.remaining_ticks <= 0) {
                box.available = true;

                std::cout << "A new box has appeared" << std::endl;

                Message message(BOX_APPEARED);
                clients.sendMessageToClients(message);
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
