#include "net.h"

#include <cstdlib>
#include <iostream>
#include <thread>

static sock_t peer = BAD_SOCK;

static void reader_loop()
{
    std::string msg;

    while (recv_msg(peer, msg)) {
        if (!msg.empty() && msg[0] == 'A') {
            std::cout << "  ack received\n";
            continue;
        }

        std::string text = (msg.size() > 1) ? msg.substr(1) : std::string();

        std::cout << "peer: " << text << std::flush;
        send_msg(peer, "A");

        if (text.rfind("bye", 0) == 0) {
            break;
        }
    }

    std::cout << "peer left\n";
    std::exit(0);
}

int main()
{
    net_init();

    sock_t server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == BAD_SOCK) {
        std::cout << "socket creation failed\n";
        return 1;
    }

    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR,
               reinterpret_cast<char *>(&opt), sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8084);

    if (bind(server, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::cout << "bind failed on port 8084\n";
        return 1;
    }
    if (listen(server, 5) < 0) {
        std::cout << "listen failed\n";
        return 1;
    }

    std::cout << "chat server waiting on port 8084\n";

    peer = accept(server, nullptr, nullptr);
    if (peer == BAD_SOCK) {
        std::cout << "accept failed\n";
        return 1;
    }

    nodelay(peer);
    std::cout << "client connected, type bye to leave\n";

    std::thread(reader_loop).detach();

    std::string line;

    while (std::getline(std::cin, line)) {
        send_msg(peer, "D" + line + "\n");

        if (line.rfind("bye", 0) == 0) {
            break;
        }
    }

    std::cout << "chat ended\n";

    sock_close(peer);
    sock_close(server);
    net_done();

    return 0;
}
