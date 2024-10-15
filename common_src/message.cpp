#include "message.h"

Message::Message(const std::string& player_name, const uint8_t& reward_id):
        type(BOX_PICKED), player_name(player_name), reward_id(reward_id) {}

Message::Message(): type(BOX_APPEARED), player_name(""), reward_id(0) {}

message_type Message::get_type() const { return type; }

const std::string& Message::get_player_name() const {
    if (type != BOX_PICKED) {
        throw std::logic_error("No player name for this message type");
    }
    return player_name;
}

const uint8_t Message::get_reward_id() const {
    if (type != BOX_PICKED) {
        throw std::logic_error("No reward id for this message type");
    }
    return reward_id;
}
