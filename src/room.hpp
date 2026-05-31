#pragma once

#include <cstdint>
#include <deque>
#include <memory>
#include <unordered_set>

#include "user.hpp"

namespace archat {

constexpr std::uint16_t MAX_RECENT_MSGS = 100;

class ChatRoom {
   public:
    void join(std::shared_ptr<User> user);
    void leave(std::shared_ptr<User> user);
    void broadcast_message(const std::string& msg);

   private:
    std::unordered_set<std::shared_ptr<User>> users_;
    std::deque<std::string> recent_msgs_;
    enum { max_recent_msgs = 100 };
};

}  // namespace archat
