#include <iostream>
#include <stdexcept>

#include "server.h"

int main(int argc, char const* argv[]) {
    const std::string servname = argv[1];
    try {
        Server server(servname);
        server.wait_disconnection();
    } catch (const std::runtime_error& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
