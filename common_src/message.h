#ifndef MESSAGE_H
#define MESSAGE_H

#include <cstdint>
#include <stdexcept>
#include <string>

enum message_type { BOX_PICKED, BOX_APPEARED };

class Message {
private:
    // cppcheck-suppress unusedStructMember
    message_type type;
    // cppcheck-suppress unusedStructMember
    std::string player_name;
    // cppcheck-suppress unusedStructMember
    uint8_t reward_id;
    // cppcheck-suppress unusedStructMember
    std::string weapon_name;

public:
    // Construye el mensaje con el player_name y el reward_id. se encarga de asignar un weapon_name
    // segun el reward_id recibido Recomendado usar para mensajes del tipo BOX_PICKUP
    Message(message_type type, const std::string& player_name, const uint8_t& reward_id);

    // Construye el mensaje solo con el tipo indicado por parametro, los demas atributos los
    // inicializa vacios o en 0 Recomendado usar para mensajes del tipo BOX_APPEARED
    explicit Message(message_type type);

    message_type get_type() const;
    const std::string& getPlayerName() const;

    const std::string& getWeaponName() const;

    const uint8_t getRewardId() const;
};

#endif  // MESSAGE_H
