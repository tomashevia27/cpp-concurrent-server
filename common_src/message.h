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
    Message(const std::string& player_name, const uint8_t& reward_id);
    Message();

    message_type get_type() const;
    const std::string& getPlayerName() const;

    const std::string& getWeaponName() const;

    const uint8_t getRewardId() const;
};

#endif  // MESSAGE_H
