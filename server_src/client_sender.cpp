#include "client_sender.h"
#include "server_protocol.h"

    Sender::Sender(Socket& skt, Queue<std::string, std::deque<std::string>>& queue_server_msg) 
        : skt_client(skt),
          queue_server_msg(queue_server_msg){
    }
    
    void Sender::run() {
        while (_keep_running) {
            std::string message = queue_server_msg.pop();
            if ((unsigned char)(message[1]) == 0x04)
                ServerProtocol::sendReward(skt_client,message);  // ver esto y el protocolo!
            else
                ServerProtocol::sendNewBox(skt_client);
        }
    }
    
    Sender::~Sender(){
    }
