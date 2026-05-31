#pragma once

#include <boost/asio/awaitable.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/steady_timer.hpp>
#include <deque>
#include <memory>

#include "room.hpp"
#include "user.hpp"

namespace archat {

class ChatSession : public User,
                    public std::enable_shared_from_this<ChatSession> {
   public:
    explicit ChatSession(boost::asio::ip::tcp::socket socket,
                         ChatRoom& chat_room);

    virtual ~ChatSession();

    void start();
    void send_message(const std::string& msg);

   private:
    boost::asio::ip::tcp::socket socket_;
    boost::asio::steady_timer timer_;
    ChatRoom& chat_room_;
    std::deque<std::string> write_msgs_;

    boost::asio::awaitable<void> reader();
    boost::asio::awaitable<void> writer();
    void stop();
};

}  // namespace archat
