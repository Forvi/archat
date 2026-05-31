#include <fmt/base.h>
#include <fmt/format.h>
#include <sys/socket.h>
#include <uuid/uuid.h>

#include <boost/asio.hpp>
#include <boost/asio/awaitable.hpp>
#include <boost/asio/buffer.hpp>
#include <boost/asio/detached.hpp>
#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/ip/udp.hpp>
#include <boost/asio/read_until.hpp>
#include <boost/asio/registered_buffer.hpp>
#include <boost/asio/signal_set.hpp>
#include <boost/asio/streambuf.hpp>
#include <boost/asio/use_awaitable.hpp>
#include <boost/asio/write.hpp>
#include <boost/system/detail/error_code.hpp>
#include <csignal>
#include <exception>
#include <memory>
#include <utility>

#include "room.hpp"
#include "session.hpp"

namespace asio = boost::asio;

constexpr unsigned short PORT = 8080;

asio::awaitable<void> listener(asio::ip::tcp::acceptor acceptor) {
    archat::ChatRoom room;

    for (;;) {
        std::make_shared<archat::ChatSession>(
            co_await acceptor.async_accept(asio::use_awaitable), room)
            ->start();
    }
}

int main(int argc, char* argv[]) {
    try {
        fmt::println("Server start at {}", PORT);
        asio::io_context io_context(1);
        asio::ip::tcp::acceptor acceptor =
            asio::ip::tcp::acceptor(io_context, {asio::ip::tcp::v4(), PORT});

        asio::co_spawn(io_context, listener(std::move(acceptor)),
                       asio::detached);

        asio::signal_set signals(io_context, SIGINT, SIGTERM);
        signals.async_wait([&](auto, auto) { io_context.stop(); });
        io_context.run();
    } catch (std::exception& e) {
        fmt::format_error(e.what());
    }
}
