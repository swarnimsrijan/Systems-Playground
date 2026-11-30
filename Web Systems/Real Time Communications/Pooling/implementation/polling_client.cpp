#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <iostream>
#include <thread>

using tcp = boost::asio::ip::tcp;
namespace http = boost::beast::http;

int main() {
    while (true) {
        boost::asio::io_context ioc;
        tcp::resolver resolver(ioc);
        auto const results = resolver.resolve("127.0.0.1", "8080");

        tcp::socket socket(ioc);
        boost::asio::connect(socket, results);

        http::request<http::string_body> req{http::verb::get, "/", 11};
        req.set(http::field::host, "localhost");
        http::write(socket, req);

        boost::beast::flat_buffer buffer;
        http::response<http::string_body> res;
        http::read(socket, buffer, res);

        std::cout << res.body() << std::endl;

        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}
