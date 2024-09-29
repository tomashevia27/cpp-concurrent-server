#include "client.h"

#include <iostream>
#include <stdexcept>
#include <vector>

Cliente::Cliente(const std::string& hostname, const std::string& servname):
        protocolo(hostname, servname) {
}

void Cliente::run() {
    std::cout << "What is your name?" << std::endl;
    std::string user_name;
    std::getline(std::cin, user_name);
    // manejo error si falla el getline ------------------------------------

    std::string user_input;
    while (protocolo.conexionAbierta()) {
        std::getline(std::cin, user_input);

        if (user_input == "Exit") {  // ver esto si esto es correcto
            protocolo.cerrarConexion();
            break;
        } else if (user_input.compare(0,7,"Pickup ") == 0) {
            std::string id_str = user_input.substr(7);
            int id_box = std::atoi(id_str.c_str());
            if (id_box >= 1 && id_box <= 4) {
                protocolo.pedirCaja(user_name, id_box);
            } else {
                continue;
            }
        } else if (user_input.compare(0,5,"Read ") == 0) {
            std::string n_str = user_input.substr(5);
            int n = std::atoi(n_str.c_str());

            if (n > 0) {
                // ver como leer n mensajes ......................
            } else {
                continue;
            }
        }
    }
}
