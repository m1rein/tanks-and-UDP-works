#include <iostream>
#include <string>
#include <fstream>
#include <unistd.h> 
#include <boost/asio.hpp>

using boost::asio::ip::udp;
using namespace std;
int main(int argc, char* argv[]) {
    try {
        const char* host = "127.0.0.1";
        unsigned short port = 8080;

        if (argc > 1) host = argv[1];
        if (argc > 2) port = static_cast<unsigned short>(std::stoi(argv[2]));
        boost::asio::io_context io_context;
        udp::resolver resolver(io_context);
        auto endpoints = resolver.resolve(host, std::to_string(port));

        udp::socket socket(io_context);
        socket.open(udp::v4());
        while(true){
            std::string message = "I am alive!!!!!";
            socket.send_to(boost::asio::buffer(message), *endpoints.begin());
            sleep(1);

            std::cout << "Отправлено: " << message << "\n";

            std::array<char, 1024> recv_buffer;
            udp::endpoint sender_endpoint;
            size_t len = socket.receive_from(boost::asio::buffer(recv_buffer), sender_endpoint);

            std::string reply(recv_buffer.data(), len);
            std::cout << "Получено: " << reply << "\n";
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}