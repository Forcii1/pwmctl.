#pragma once
#include <iostream>
#include <string>
#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/asio.hpp>
#include "../json.hpp"

namespace beast = boost::beast;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = net::ip::tcp;

class SocketClient {

    public:
        net::io_context ioc;
        tcp::acceptor acceptor;
        std::optional<websocket::stream<beast::tcp_stream>> ws;
        bool send_command(const std::string& path, int value);
        bool send_command_amdgpu(const std::string& path, int pwms[],int temps[],int points, int zrpm);

        SocketClient()
            : ioc(),
            acceptor(ioc, tcp::endpoint(tcp::v4(), 9002))
        {
            std::cout << "WebSocket server listening on port 9002\n";

            acceptor.async_accept(
                [this](beast::error_code ec, tcp::socket socket) {
                    if (ec) {
                        std::cerr << "Accept error: " << ec.message() << '\n';
                        return;
                    }

                    ws.emplace(std::move(socket));

                    ws->async_accept(
                        [this](beast::error_code ec) {
                            if (ec) {
                                std::cerr << "WebSocket error: "
                                        << ec.message() << '\n';
                                ws.reset();
                                return;
                            }

                            std::cout << "Frontend connected!\n";
                        }
                    );
                }
            );
        }
        void sendStatus(const nlohmann::json& status);
    private:
        int init();
        void closesock(int sock);
        int sock = -1;
        const std::string SOCKET_PATH= "/var/run/pwmctld.sock";
};

