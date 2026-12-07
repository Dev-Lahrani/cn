#include "net.h"

#include <cmath>
#include <cstdio>
#include <iostream>
#include <sstream>

static const double PI = 3.14159265358979;

static std::string compute(const std::string &line)
{
    std::istringstream in(line);

    std::string op;
    double a = 0.0;
    double b = 0.0;

    in >> op;
    bool has_a = static_cast<bool>(in >> a);
    bool has_b = static_cast<bool>(in >> b);

    double ans = 0.0;
    bool ok = true;

    if (op == "add" && has_a && has_b) {
        ans = a + b;
    } else if (op == "sub" && has_a && has_b) {
        ans = a - b;
    } else if (op == "mul" && has_a && has_b) {
        ans = a * b;
    } else if (op == "div" && has_a && has_b) {
        if (b == 0.0) {
            ok = false;
        } else {
            ans = a / b;
        }
    } else if (op == "sin" && has_a) {
        ans = std::sin(a * PI / 180.0);
    } else if (op == "cos" && has_a) {
        ans = std::cos(a * PI / 180.0);
    } else if (op == "tan" && has_a) {
        ans = std::tan(a * PI / 180.0);
    } else {
        ok = false;
    }

    if (!ok) {
        return "Invalid input";
    }

    char out[64];
    std::snprintf(out, sizeof(out), "%.4f", ans);

    return out;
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
    addr.sin_port = htons(8082);

    if (bind(server, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        std::cout << "bind failed on port 8082\n";
        return 1;
    }
    if (listen(server, 5) < 0) {
        std::cout << "listen failed\n";
        return 1;
    }

    std::cout << "calculator server waiting on port 8082\n";

    sock_t client = accept(server, nullptr, nullptr);
    if (client == BAD_SOCK) {
        std::cout << "accept failed\n";
        return 1;
    }

    nodelay(client);

    while (true) {
        std::string line;

        if (!recv_msg(client, line)) {
            break;
        }

        if (line == "exit") {
            std::cout << "client closed the connection\n";
            break;
        }

        std::cout << "request: " << line << '\n';

        send_msg(client, "ACK " + line);

        std::string reply = compute(line);

        send_msg(client, reply);
        std::cout << "reply: " << reply << '\n';
    }

    sock_close(client);
    sock_close(server);
    net_done();

    return 0;
}
