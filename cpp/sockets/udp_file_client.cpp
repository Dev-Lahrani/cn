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

    sock_t sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == BAD_SOCK) {
        std::cout << "socket creation failed\n";
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8083);
    addr.sin_addr.s_addr = inet_addr(ip);

    std::cout << "sending " << name << " to " << ip << ":8083\n";

    sendto(sock, name.data(), static_cast<int>(name.size()), 0,
           reinterpret_cast<sockaddr *>(&addr), sizeof(addr));

    char buf[512];
    int total = 0;
    int n = 0;

    while ((n = static_cast<int>(fread(buf, 1, sizeof(buf), f))) > 0) {
        sendto(sock, buf, n, 0,
               reinterpret_cast<sockaddr *>(&addr), sizeof(addr));
        total += n;
        std::cout << "sent " << n << " bytes\n";
    }

    sendto(sock, buf, 0, 0,
           reinterpret_cast<sockaddr *>(&addr), sizeof(addr));

    fclose(f);

    std::cout << "total sent: " << total << " bytes\n";
    std::cout << "not waiting for any ack, udp does not guarantee delivery\n";

    sock_close(sock);
    net_done();

    return 0;
}
