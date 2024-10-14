#include <cstdint>
#include <iostream>
#include <vector>

#include "client.h"

int main(int argc, char const* argv[]) {
    if (argc < 3) {
        std::cerr << "Ejecución incorrecta. Se espera " << argv[0] << " <host> <puerto>\n";
        return -1;
    }

    const std::string hostname = argv[1];
    const std::string servname = argv[2];

    try {
        Cliente cliente(hostname, servname);
        cliente.run();
    } catch (const std::runtime_error& e) {  // esta bien catcheada esta excepción?
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
