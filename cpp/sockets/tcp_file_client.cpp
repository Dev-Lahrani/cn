#include "net.h"

#include <cstdio>
#include <iostream>

int main(int argc, char **argv)
{
    const char *ip = peer_ip(argc, argv);

    std::string name;
    std::cout << "file name: ";
    if (!(std::cin >> name)) {
        std::cout << "no file name given\n";
        return 1;
    }

    FILE *f = fopen(name.c_str(), "rb");
    if (f == nullptr) {
        std::cout << "cannot open " << name << '\n';
        return 1;
    }

    net_init();

    sock_t s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == BAD_SOCK) {
        std::cout << "socket creation failed\n";
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8081);
    addr.sin_addr.s_addr = inet_addr(ip);

    if (connect(s, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::cout << "connect failed\n";
        return 1;
    }

    nodelay(s);
    std::cout << "connected to " << ip << ":8081\n";

    send_msg(s, name);
    std::cout << "sending " << name << '\n';

    char buf[512];
    int block = 0;
    int total = 0;
    int n = 0;

    while ((n = static_cast<int>(fread(buf, 1, sizeof(buf), f))) > 0) {
        std::uint32_t len = htonl(static_cast<std::uint32_t>(n));

        if (!send_all(s, &len, sizeof(len))) {
            break;
        }
        if (!send_all(s, buf, static_cast<size_t>(n))) {
            break;
        }

        total += n;
        block++;

        std::string ack;
        if (!recv_msg(s, ack)) {
            std::cout << "no ack for block " << block << '\n';
            break;
        }

        std::cout << "sent block " << block << " (" << n << " bytes), ack: " << ack << '\n';
    }

    std::uint32_t zero = 0;
    send_all(s, &zero, sizeof(zero));
    fclose(f);

    std::cout << "total sent: " << total << " bytes in " << block << " blocks\n";

    std::string ack;
    if (recv_msg(s, ack)) {
        std::cout << "server says: " << ack << '\n';
    }

    sock_close(s);
    net_done();

    return 0;
}
