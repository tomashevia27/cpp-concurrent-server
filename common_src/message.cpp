#include "message.h"

Message::Message(message_type type, const std::string& player_name, const uint8_t& reward_id):
        type(type), player_name(player_name), reward_id(reward_id) {
    switch (reward_id) {
        case 0x10:
            weapon_name = "Bazooka";
            break;
        case 0x11:
            weapon_name = "Chainsaw";
            break;
        case 0x12:
            weapon_name = "Death ray";
            break;
        case 0x13:
            weapon_name = "Shotgun";
            break;
    }
}

Message::Message(message_type type): type(type), player_name(""), reward_id(0), weapon_name("") {}

message_type Message::get_type() const { return type; }

const std::string& Message::getPlayerName() const { return player_name; }

const std::string& Message::getWeaponName() const { return weapon_name; }

const uint8_t Message::getRewardId() const { return reward_id; }
