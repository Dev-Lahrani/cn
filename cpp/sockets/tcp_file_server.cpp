#include "net.h"

#include <cstdio>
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
    addr.sin_port = htons(8081);

    if (bind(server, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::cout << "bind failed on port 8081\n";
        return 1;
    }
    if (listen(server, 5) < 0) {
        std::cout << "listen failed\n";
        return 1;
    }

    std::cout << "file server waiting on port 8081\n";

    sock_t client = accept(server, nullptr, nullptr);
    if (client == BAD_SOCK) {
        std::cout << "accept failed\n";
        return 1;
    }

    nodelay(client);

    std::string name;
    if (!recv_msg(client, name)) {
        std::cout << "no file name received\n";
        return 1;
    }

    std::string path = "received_" + name;
    FILE *f = fopen(path.c_str(), "wb");
    if (f == nullptr) {
        std::cout << "cannot create " << path << '\n';
        return 1;
    }

    std::cout << "receiving file: " << name << '\n';

    int block = 0;
    int total = 0;

    while (true) {
        std::uint32_t len = 0;

        if (!recv_all(client, &len, sizeof(len))) {
            break;
        }

        len = ntohl(len);
        if (len == 0 || len > (1u << 20)) {
            break;
        }

        std::string data(len, '\0');
        if (!recv_all(client, &data[0], len)) {
            break;
        }

        fwrite(data.data(), 1, len, f);
        total += static_cast<int>(len);
        block++;

        send_msg(client, "block " + std::to_string(block) + " ok");
        std::cout << "received block " << block << " (" << len << " bytes), ack sent\n";
    }

    fclose(f);
    std::cout << "file saved as " << path << " (" << total << " bytes)\n";

    send_msg(client, "File received OK");
    std::cout << "final ack sent\n";

    sock_close(client);
    sock_close(server);
    net_done();

    return 0;
}
