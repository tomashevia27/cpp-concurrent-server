#include "client.h"

#include <iostream>
#include <stdexcept>
#include <vector>

#include "../common_src/liberror.h"

Cliente::Cliente(const std::string& hostname, const std::string& servname):
        protocolo(hostname, servname) {}

void Cliente::enviarMensaje(const std::string& user_name, const std::string& user_input) {
    std::string id_str = user_input.substr(7);
    int id_box = std::atoi(id_str.c_str());
    if (id_box >= 1 && id_box <= 4) {
        protocolo.pedirCaja(user_name, id_box);  // La excepción sube si hay un error.
    } else {
        std::cerr << "ID de caja no válido. Debe estar entre 1 y 4." << std::endl;
    }
}

void Cliente::recibirMensajes(const std::string& user_input) {
    std::string n_str = user_input.substr(5);
    int n = std::atoi(n_str.c_str());
    for (int i = 0; i < n; ++i) {
        Message message = protocolo.recibirMensaje();
        if (message.get_type() == BOX_PICKED)
            std::cout << message.getPlayerName() + " picked up a " + message.getWeaponName()
                      << std::endl;
        else
            std::cout << "A new box has appeared" << std::endl;
    }
}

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

        if (user_input.compare(0, 7, "Pickup ") == 0) {
            enviarMensaje(user_name, user_input);
        } else if (user_input.compare(0, 5, "Read ") == 0) {
            recibirMensajes(user_input);
        }
    }
}
