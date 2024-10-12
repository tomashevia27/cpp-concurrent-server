#include "client.h"

#include <iostream>
#include <stdexcept>
#include <vector>

#include "../common_src/liberror.h"

Cliente::Cliente(const std::string& hostname, const std::string& servname):
        protocolo(hostname, servname) {}

void Cliente::run() {
    std::cout << "What is your name?" << std::endl;
    std::string user_name;
    std::getline(std::cin, user_name);

    std::string user_input;
    while (protocolo.conexionAbierta()) {
        std::getline(std::cin, user_input);

        if (user_input == "Exit") {
            protocolo.cerrarConexion();
            break;
        }

        try {
            if (user_input.compare(0, 7, "Pickup ") == 0) {
                std::string id_str = user_input.substr(7);
                int id_box = std::atoi(id_str.c_str());
                if (id_box >= 1 && id_box <= 4) {
                    //                if (protocolo.pedirCaja(user_name, id_box) < 0) {
                    //                    std::cerr << "Error: No se pudo enviar la solicitud para
                    //                    recoger la caja."
                    //                              << std::endl;
                    //                }
                    protocolo.pedirCaja(user_name, id_box);
                }
            } else if (user_input.compare(0, 5, "Read ") == 0) {
                std::string n_str = user_input.substr(5);
                int n = std::atoi(n_str.c_str());
                if (n > 0) {
                    protocolo.recibirMensajes(n);
                }
            }
        } catch (const LibError&) {
            protocolo.cerrarConexion();
        }
    }
}
