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

int main(int argc, char **argv)
{
    const char *ip = peer_ip(argc, argv);

    net_init();

    peer = socket(AF_INET, SOCK_STREAM, 0);
    if (peer == BAD_SOCK) {
        std::cout << "socket creation failed\n";
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8084);
    addr.sin_addr.s_addr = inet_addr(ip);

    if (connect(peer, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::cout << "connect failed\n";
        return 1;
    }

    nodelay(peer);

    std::cout << "connected to chat server on " << ip << ":8084\n";
    std::cout << "type bye to leave\n";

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
    net_done();

    return 0;
}
