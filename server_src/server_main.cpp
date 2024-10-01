#include "server.h"

#include <stdexcept>
#include <iostream>

int main(int argc, char const *argv[])
{
    const std::string servname = argv[1];
    try {
        Server server(servname);
        //server.runServer();
    } catch (const std::runtime_error& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}