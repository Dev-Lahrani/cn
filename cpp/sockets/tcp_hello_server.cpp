#include "net.h"

#include <iostream>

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
    addr.sin_port = htons(8080);

    if (bind(server, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::cout << "bind failed on port 8080\n";
        return 1;
    }
    if (listen(server, 5) < 0) {
        std::cout << "listen failed\n";
        return 1;
    }

    std::cout << "server listening on port 8080\n";

    sock_t client = accept(server, nullptr, nullptr);
    if (client == BAD_SOCK) {
        std::cout << "accept failed\n";
        return 1;
    }

    nodelay(client);
    std::cout << "client connected\n";

    std::string msg;
    if (!recv_msg(client, msg)) {
        std::cout << "nothing received\n";
        return 1;
    }
    std::cout << "client says: " << msg << '\n';

    send_msg(client, "ACK");
    std::cout << "ack sent\n";

    send_msg(client, "Hello from server");
    std::cout << "hello sent\n";

    sock_close(client);
    sock_close(server);
    net_done();

    return 0;
}
