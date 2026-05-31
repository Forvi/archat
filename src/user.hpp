#pragma once

#include <uuid/uuid.h>

#include <string>

namespace archat {

class User {
   public:
    explicit User() = default;
    virtual ~User() = default;

    virtual void send_message(const std::string& msg) = 0;

    const std::string& get_name() { return username_; }

   private:
    uuid_t uuid_;
    std::string username_;
};

}  // namespace archat
