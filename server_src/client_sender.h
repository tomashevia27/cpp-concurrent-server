#ifndef CLIENT_SENDER_H
#define CLIENT_SENDER_H

#include "../common_src/thread.h"
#include "../common_src/queue.h"
#include "../common_src/socket.h"

class Sender : public Thread {
    private:
        Socket& skt_client;
        Queue<std::string, std::deque<std::string>>& queue_server_msg;

    public:
        Sender(Socket& skt, Queue<std::string, std::deque<std::string>>& queue_server_msg);
        void run() override;
        
        Sender(const Sender&) = delete; 
        Sender& operator=(const Sender&) = delete; 

        ~Sender();
};

#endif //CLIENT_SENDER_H
