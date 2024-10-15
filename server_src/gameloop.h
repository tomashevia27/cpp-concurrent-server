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
    std::vector<Box> boxes;

    void initializeBoxes();
    void processClientCommands();
    void updateBoxes();
    void sendMessageToAllClients(const Message& message);

public:
    Gameloop(Queue<std::tuple<std::string, uint8_t>>& client_commands_queue,
             ThreadSafeClientList& clients);
    void run() override;
};

#endif  // GAMELOOP_H
