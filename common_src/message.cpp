#include "message.h"

Message::Message(const std::string& player_name, const std::string& reward_name):
        type(BOX_PICKED), player_name(player_name), reward_name(reward_name) {}

Message::Message(): type(BOX_APPEARED), player_name(""), reward_name("") {}

message_type Message::get_type() const { return type; }

const std::string& Message::get_player_name() const {
    if (type != BOX_PICKED) {
        throw std::logic_error("No player name for this message type");
    }
    return player_name;
}

const std::string& Message::get_reward_name() const {
    if (type != BOX_PICKED) {
        throw std::logic_error("No reward name for this message type");
    }
    return reward_name;
}
