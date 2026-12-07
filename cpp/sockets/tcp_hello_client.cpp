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
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr(ip);

    std::cout << "connecting to " << ip << ":8080\n";

    if (connect(s, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::cout << "connect failed\n";
        return 1;
    }

    nodelay(s);
    std::cout << "connected\n";

    send_msg(s, "Hello from client");
    std::cout << "sent: Hello from client\n";

    std::string reply;
    if (!recv_msg(s, reply)) {
        std::cout << "no ack\n";
        return 1;
    }
    std::cout << "ack received: " << reply << '\n';

    if (!recv_msg(s, reply)) {
        std::cout << "no reply\n";
        return 1;
    }
    std::cout << "server says: " << reply << '\n';

    sock_close(s);
    net_done();

    return 0;
}
