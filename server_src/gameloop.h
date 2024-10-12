#ifndef GAMELOOP_H
#define GAMELOOP_H

#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

#include "../common_src/listThreadSafe.h"
#include "../common_src/queue.h"
#include "../common_src/thread.h"

#include "client.h"

struct Box {
    // int id; // nose si es necesario
    // cppcheck-suppress unusedStructMember
    std::string item;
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
    ThreadSafeList<Client*>& clients;
    std::unordered_map<uint8_t, Box> boxes;

    void initializeBoxes();
    void processClientCommands();
    void updateBoxes();
    void sendMessageToAllClients(const std::string& message);

public:
    Gameloop(Queue<std::tuple<std::string, uint8_t>>& client_commands_queue,
             ThreadSafeList<Client*>& clients);
    void run() override;
};

#endif  // GAMELOOP_H
