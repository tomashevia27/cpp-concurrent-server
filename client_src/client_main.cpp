#include <cstdint>
#include <iostream>
#include <vector>

#include "../common_src/liberror.h"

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
    } catch (const LibError& e) {
        std::cerr << "Ocurrio un error en la comunicacion con el servidor: " << e.what()
                  << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error inesperado: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
