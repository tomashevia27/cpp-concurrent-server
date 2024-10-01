#ifndef CLIENT_RECEIVER_H
#define CLIENT_RECEIVER_H

#include "../common_src/thread.h"
#include "../common_src/socket.h"
#include "../common_src/queue.h"
#include <mutex>
#include <queue>
#include <iostream>

class Receiver : public Thread {
    private:
        Socket& skt_client;
        Queue<std::tuple<std::string, uint8_t>>& client_commands_queue;

    public:
        Receiver(Socket& socket, Queue<std::tuple<std::string, uint8_t>>& client_commands_queue);
        void run() override;
        
        Receiver(const Receiver&) = delete; 
        Receiver& operator=(const Receiver&) = delete; 
        
        ~Receiver();
};

#endif //CLIENT_RECEIVER_H
