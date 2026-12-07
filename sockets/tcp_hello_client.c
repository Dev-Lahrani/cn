#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET sock_t;
#define BAD_SOCK INVALID_SOCKET
#define sock_close closesocket
static void net_init(void)
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);
}
static void net_done(void)
{
    WSACleanup();
}
#else
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
typedef int sock_t;
#define BAD_SOCK (-1)
#define sock_close close
static void net_init(void) {}
static void net_done(void) {}
#endif

#define PORT 8080

static int send_all(sock_t s, const void *p, int len)
{
    const char *buf = (const char *)p;
    int sent = 0;
    int n;

    while (sent < len) {
        n = send(s, buf + sent, len - sent, 0);
        if (n <= 0) {
            return -1;
        }
        sent += n;
    }
    return 0;
}

static int recv_all(sock_t s, void *p, int len)
{
    char *buf = (char *)p;
    int got = 0;
    int n;

    while (got < len) {
        n = recv(s, buf + got, len - got, 0);
        if (n <= 0) {
            return -1;
        }
        got += n;
    }
    return 0;
}

static int send_msg(sock_t s, const char *text)
{
    unsigned int len = htonl((unsigned int)strlen(text));

    if (send_all(s, &len, 4) < 0) {
        return -1;
    }
    return send_all(s, text, (int)strlen(text));
}

static int recv_msg(sock_t s, char *buf, int max)
{
    unsigned int len;

    if (recv_all(s, &len, 4) < 0) {
        return -1;
    }
    len = ntohl(len);
    if (len >= (unsigned int)max) {
        return -1;
    }
    if (len > 0 && recv_all(s, buf, (int)len) < 0) {
        return -1;
    }
    buf[len] = '\0';
    return (int)len;
}

int main(int argc, char **argv)
{
    sock_t s;
    struct sockaddr_in addr;
    char buf[256];
    const char *ip = (argc > 1) ? argv[1] : "127.0.0.1";

    net_init();

    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == BAD_SOCK) {
        printf("socket creation failed\n");
        return 1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = inet_addr(ip);

    printf("connecting to %s:%d\n", ip, PORT);

    if (connect(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("connect failed\n");
        return 1;
    }

    {
        int one = 1;
        setsockopt(s, IPPROTO_TCP, TCP_NODELAY, (char *)&one, sizeof(one));
    }
    printf("connected\n");

    send_msg(s, "Hello from client");
    printf("sent: Hello from client\n");

    if (recv_msg(s, buf, sizeof(buf)) < 0) {
        printf("no ack\n");
        return 1;
    }
    printf("ack received: %s\n", buf);

    if (recv_msg(s, buf, sizeof(buf)) < 0) {
        printf("no reply\n");
        return 1;
    }
    printf("server says: %s\n", buf);

    sock_close(s);
    net_done();
    return 0;
}
