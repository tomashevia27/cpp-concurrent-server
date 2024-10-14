#ifndef CLIENT_SENDER_H
#define CLIENT_SENDER_H

#include <deque>
#include <string>

#include "../common_src/message.h"
#include "../common_src/queue.h"
#include "../common_src/socket.h"
#include "../common_src/thread.h"

class Sender: public Thread {
private:
    Socket& skt_client;
    Queue<Message, std::deque<Message>>& queue_server_msg;

public:
    Sender(Socket& skt, Queue<Message, std::deque<Message>>& queue_server_msg);
    void run() override;

    Sender(const Sender&) = delete;
    Sender& operator=(const Sender&) = delete;

    ~Sender();
};

#endif  // CLIENT_SENDER_H
