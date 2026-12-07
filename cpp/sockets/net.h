#pragma once

#include <cstdint>
#include <cstring>
#include <string>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
using sock_t = SOCKET;
using addrlen_t = int;
const sock_t BAD_SOCK = INVALID_SOCKET;
inline void sock_close(sock_t s) { closesocket(s); }
inline void net_init() { WSADATA w; WSAStartup(MAKEWORD(2, 2), &w); }
inline void net_done() { WSACleanup(); }
#else
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
using sock_t = int;
using addrlen_t = socklen_t;
const sock_t BAD_SOCK = -1;
inline void sock_close(sock_t s) { close(s); }
inline void net_init() {}
inline void net_done() {}
#endif

inline const char *peer_ip(int argc, char **argv)
{
    return (argc > 1) ? argv[1] : "127.0.0.1";
}

inline void nodelay(sock_t s)
{
    int one = 1;
    setsockopt(s, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<char *>(&one), sizeof(one));
}

inline bool send_all(sock_t s, const void *p, size_t len)
{
    const char *buf = static_cast<const char *>(p);
    size_t sent = 0;

    while (sent < len) {
        int n = static_cast<int>(send(s, buf + sent, static_cast<int>(len - sent), 0));
        if (n <= 0) {
            return false;
        }
        sent += static_cast<size_t>(n);
    }

    return true;
}

inline bool recv_all(sock_t s, void *p, size_t len)
{
    char *buf = static_cast<char *>(p);
    size_t got = 0;

    while (got < len) {
        int n = static_cast<int>(recv(s, buf + got, static_cast<int>(len - got), 0));
        if (n <= 0) {
            return false;
        }
        got += static_cast<size_t>(n);
    }

    return true;
}

inline bool send_msg(sock_t s, const std::string &text)
{
    std::uint32_t len = htonl(static_cast<std::uint32_t>(text.size()));

    if (!send_all(s, &len, sizeof(len))) {
        return false;
    }

    return text.empty() || send_all(s, text.data(), text.size());
}

inline bool recv_msg(sock_t s, std::string &out)
{
    std::uint32_t len = 0;

    if (!recv_all(s, &len, sizeof(len))) {
        return false;
    }

    len = ntohl(len);
    if (len > (1u << 20)) {
        return false;
    }

    out.assign(len, '\0');

    if (len > 0 && !recv_all(s, &out[0], len)) {
        return false;
    }

    return true;
}
