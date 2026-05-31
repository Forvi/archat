#include "session.hpp"

#include <boost/asio/buffer.hpp>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>
#include <boost/asio/read_until.hpp>
#include <boost/asio/redirect_error.hpp>
#include <boost/asio/registered_buffer.hpp>
#include <boost/asio/use_awaitable.hpp>
#include <boost/asio/write.hpp>
#include <chrono>
#include <cstddef>
#include <exception>

#include "user.hpp"

namespace archat {

namespace asio = boost::asio;
using tcp = asio::ip::tcp;

ChatSession::ChatSession(tcp::socket socket, ChatRoom& chat_room)
    : User(),
      socket_(std::move(socket)),
      timer_(socket_.get_executor()),
      chat_room_(chat_room) {
    timer_.expires_at(std::chrono::steady_clock::time_point::max());
}

ChatSession::~ChatSession() {};

void ChatSession::start() {
    chat_room_.join(shared_from_this());

    asio::co_spawn(
        socket_.get_executor(),
        [self = shared_from_this()] { return self->reader(); }, asio::detached);

    asio::co_spawn(
        socket_.get_executor(),
        [self = shared_from_this()] { return self->writer(); }, asio::detached);
}

void ChatSession::send_message(const std::string& msg) {
    write_msgs_.push_back(msg);
    timer_.cancel_one();
}

boost::asio::awaitable<void> ChatSession::reader() {
    try {
        for (std::string read_msg;;) {
            std::size_t n = co_await asio::async_read_until(
                socket_, asio::dynamic_buffer(read_msg, 1024), "\n",
                asio::use_awaitable);

            chat_room_.broadcast_message(read_msg.substr(0, n));
            read_msg.erase(0, n);
        }
    } catch (std::exception&) {
        stop();
    }
}

boost::asio::awaitable<void> ChatSession::writer() {
    try {
        while (socket_.is_open()) {
            if (write_msgs_.empty()) {
                boost::system::error_code ec;
                co_await timer_.async_wait(
                    asio::redirect_error(asio::use_awaitable, ec));
            } else {
                co_await asio::async_write(socket_,
                                           asio::buffer(write_msgs_.front()),
                                           asio::use_awaitable);
                write_msgs_.pop_front();
            }
        }
    } catch (std::exception&) {
        stop();
    }
}

void ChatSession::stop() {
    chat_room_.leave(shared_from_this());
    socket_.close();
    timer_.cancel();
}

}  // namespace archat
