#include <boost/beast.hpp>
#include <boost/asio.hpp>
#include <iostream>

using tcp = boost::asio::ip::tcp;
namespace http = boost::beast::http;

int main() {
    boost::asio::io_context ioc;
    tcp::acceptor acceptor(ioc, {tcp::v4(), 8080});

    int counter = 0;

    while (true) {
        tcp::socket socket(ioc);
        acceptor.accept(socket);

        boost::beast::flat_buffer buffer;
        http::request<http::string_body> req;
        http::read(socket, buffer, req);

        http::response<http::string_body> res{
            http::status::ok, req.version()
        };
        res.body() = "Counter = " + std::to_string(++counter);
        res.prepare_payload();

        http::write(socket, res);
    }
}
