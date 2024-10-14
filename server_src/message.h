#ifndef MESSAGE_H
#define MESSAGE_H

#include <cstdint>
#include <stdexcept>
#include <string>

enum message_type { BOX_PICKED, BOX_APPEARED };

class Message {
private:
    message_type type;
    std::string player_name;
    std::string reward_name;

public:
    Message(const std::string& player_name, const std::string& reward_name);
    Message();

    message_type get_type() const;
    const std::string& get_player_name() const;
    const std::string& get_reward_name() const;
};

#endif  // MESSAGE_H
