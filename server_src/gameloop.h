#ifndef GAMELOOP_H
#define GAMELOOP_H

#include "../common_src/thread.h"
#include "../common_src/queue.h"
#include "../common_src/listThreadSafe.h"
#include "client.h"

struct Box {             
    int id;
    std::string item;
    int respawn_time;    
    int remaining_ticks; 
    bool available;      
};

class Gameloop : public Thread {
    private:
        Queue<std::tuple<std::string, uint8_t>>& client_commands_queue;
        ThreadSafeList<Client*>& clients;
        std::vector<Box> boxes;

        void initializeBoxes(); 
        void processClientCommands();
        void updateBoxes();
        void sendMessageToAllClients(const std::string& message);

    public:
        Gameloop(Queue<std::tuple<std::string, uint8_t>>& client_commands_queue, ThreadSafeList<Client*>& clients);
        void run() override;
};

#endif //GAMELOOP_H
