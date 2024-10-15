#include "message.h"

Message::Message(const std::string& player_name, const uint8_t& reward_id):
        type(BOX_PICKED), player_name(player_name), reward_id(reward_id) {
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

Message::Message(): type(BOX_APPEARED), player_name(""), reward_id(0) {}

message_type Message::get_type() const { return type; }

const std::string& Message::getPlayerName() const {
    if (type != BOX_PICKED) {
        throw std::logic_error("No player name for this message type");
    }
    return player_name;
}

const std::string& Message::getWeaponName() const {
    if (type != BOX_PICKED) {
        throw std::logic_error("No player name for this message type");
    }
    return weapon_name;
}


const uint8_t Message::getRewardId() const {
    if (type != BOX_PICKED) {
        throw std::logic_error("No reward id for this message type");
    }
    return reward_id;
}
