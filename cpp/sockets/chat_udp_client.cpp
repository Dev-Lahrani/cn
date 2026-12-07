#include "net.h"

#include <cstdlib>
#include <iostream>
#include <thread>

static sock_t sock = BAD_SOCK;
static sockaddr_in peer{};

static void reader_loop()
{
    std::string buf(1024, '\0');

    while (true) {
        sockaddr_in from{};
        addrlen_t fromlen = sizeof(from);

        int n = static_cast<int>(recvfrom(sock, &buf[0], buf.size(), 0,
                                          reinterpret_cast<sockaddr *>(&from), &fromlen));
        if (n <= 0) {
            continue;
        }

        std::string text = buf.substr(0, static_cast<size_t>(n));

        std::cout << "peer: " << text << std::flush;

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

    sock = socket(AF_INET, SOCK_DGRAM, 0);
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
    addr.sin_port = htons(8086);

    if (bind(sock, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::cout << "bind failed on port 8086\n";
        return 1;
    }

    peer.sin_family = AF_INET;
    peer.sin_port = htons(8085);
    peer.sin_addr.s_addr = inet_addr(ip);

    std::cout << "udp chat client on 8086, peer " << ip << ":8085\n";
    std::cout << "type bye to leave\n";

    std::thread(reader_loop).detach();

    std::string line;

    while (std::getline(std::cin, line)) {
        std::string out = line + "\n";

        sendto(sock, out.data(), static_cast<int>(out.size()), 0,
               reinterpret_cast<sockaddr *>(&peer), sizeof(peer));

        if (line.rfind("bye", 0) == 0) {
            break;
        }
    }

    std::cout << "chat ended\n";

    sock_close(sock);
    net_done();

    return 0;
}
