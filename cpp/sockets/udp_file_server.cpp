#include "net.h"

#include <cstdio>
#include <iostream>

int main()
{
    net_init();

    sock_t sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == BAD_SOCK) {
        std::cout << "socket creation failed\n";
        return 1;
    }

    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR,
               reinterpret_cast<char *>(&opt), sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8083);

    if (bind(sock, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::cout << "bind failed on port 8083\n";
        return 1;
    }

    std::cout << "udp file server waiting on port 8083\n";

    sockaddr_in from{};
    addrlen_t fromlen = sizeof(from);
    char buf[512];

    int n = static_cast<int>(recvfrom(sock, buf, sizeof(buf), 0,
                                      reinterpret_cast<sockaddr *>(&from), &fromlen));
    if (n <= 0) {
        std::cout << "no file name received\n";
        return 1;
    }

    std::string name(buf, static_cast<size_t>(n));
    std::string path = "received_" + name;

    FILE *f = fopen(path.c_str(), "wb");
    if (f == nullptr) {
        std::cout << "cannot create " << path << '\n';
        return 1;
    }

    std::cout << "receiving file: " << name << '\n';

    int total = 0;

    while (true) {
        fromlen = sizeof(from);
        n = static_cast<int>(recvfrom(sock, buf, sizeof(buf), 0,
                                      reinterpret_cast<sockaddr *>(&from), &fromlen));
        if (n < 0) {
            break;
        }
        if (n == 0) {
            break;
        }

        fwrite(buf, 1, static_cast<size_t>(n), f);
        total += n;
    }

    fclose(f);

    std::cout << "received " << total << " bytes\n";
    std::cout << "file saved as " << path << " (" << total << " bytes)\n";
    std::cout << "no ack sent back, udp has no acknowledgements\n";

    sock_close(sock);
    net_done();

    return 0;
}
