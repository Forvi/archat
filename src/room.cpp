#include "room.hpp"

#include <fmt/core.h>

#include "utils.hpp"

namespace archat {

void ChatRoom::join(std::shared_ptr<User> user) {
    users_.insert(user);

    // load old messages
    for (auto msg : recent_msgs_) {
        user->send_message(msg);
    }

    std::string newcomer_msg = fmt::format(
        "[{}] {} joined the chat", archat::utils::time::get_formated_now_time(),
        user->get_name());

    broadcast_message(newcomer_msg);
    recent_msgs_.push_back(newcomer_msg);
}

void ChatRoom::leave(std::shared_ptr<User> user) { users_.erase(user); }

void ChatRoom::broadcast_message(const std::string& msg) {
    recent_msgs_.push_back(msg);
    while (recent_msgs_.size() > MAX_RECENT_MSGS) {
        // remove last message
        recent_msgs_.pop_front();

        for (auto user : users_) {
            user->send_message(msg);
        }
    }
}

}  // namespace archat
