#include <iostream>
#include <string>
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <unistd.h> 
#include <boost/asio.hpp>
using boost::asio::ip::udp;
using namespace std;

int main(int argc, char* argv[]) {
    try {
        boost::asio::io_context io_context;
        unsigned short port = 8080;

        if (argc > 1) {
            port = static_cast<unsigned short>(std::stoi(argv[1]));
        }

        udp::endpoint local_endpoint(udp::v4(), port);
        udp::socket socket(io_context, local_endpoint);

        cout << "UDP сервер запущен на порту " << port << endl;
        cout << "Ожидание сообщений..." << endl;
        
        ofstream log_file("messages.log", ios::app);
        if (!log_file.is_open()) {
            cerr << "Ошибка: не удалось открыть файл messages.log" << endl;
            return 1;
        }

        int message_count = 0;
        
        while (true) {
            std::array<char, 1024> recv_buffer;
            udp::endpoint remote_endpoint;

            size_t len = socket.receive_from(
                boost::asio::buffer(recv_buffer),
                remote_endpoint
            );

            string message(recv_buffer.data(), len);
            message_count++;
            
            auto now = chrono::system_clock::now();
            time_t now_time = chrono::system_clock::to_time_t(now);
            tm* local_time = localtime(&now_time);

            log_file << "[" << put_time(local_time, "%Y-%m-%d %H:%M:%S") << "] "
                     << "Сообщение #" << message_count << " от "
                     << remote_endpoint.address() << ":" 
                     << remote_endpoint.port() << " - "
                     << message << endl;
            
            log_file.flush();
            string reply = "COOL!!";
            socket.send_to(boost::asio::buffer(reply), remote_endpoint);

            cout << "Ответ отправлен\n";
            cout << "------------------------------------\n";
        }
        
        log_file.close();
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}