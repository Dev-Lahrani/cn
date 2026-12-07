#include "net.h"

#include <iostream>

int main(int argc, char **argv)
{
    const char *ip = peer_ip(argc, argv);

    net_init();

    sock_t s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == BAD_SOCK) {
        std::cout << "socket creation failed\n";
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8082);
    addr.sin_addr.s_addr = inet_addr(ip);

    if (connect(s, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::cout << "connect failed\n";
        return 1;
    }

    nodelay(s);

    std::cout << "calculator client connected to " << ip << ":8082\n";
    std::cout << "use: add 5 3 | sub 9 4 | mul 6 7 | div 8 2\n";
    std::cout << "use: sin 30 | cos 60 | tan 45   (angles in degrees)\n";
    std::cout << "type exit to stop\n";

    std::string line;

    while (true) {
        std::cout << "> " << std::flush;

        if (!std::getline(std::cin, line)) {
            break;
        }
        if (line.empty()) {
            continue;
        }

        send_msg(s, line);

        if (line == "exit") {
            break;
        }

        std::string ack;
        if (!recv_msg(s, ack)) {
            break;
        }
        std::cout << "server ack: " << ack << '\n';

        std::string reply;
        if (!recv_msg(s, reply)) {
            break;
        }
        std::cout << "answer: " << reply << '\n';
    }

    sock_close(s);
    net_done();

    return 0;
}
