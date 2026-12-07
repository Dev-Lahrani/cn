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

#define PORT 8081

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
    const char *ip = (argc > 1) ? argv[1] : "127.0.0.1";
    unsigned int len;
    char buf[512];
    char ack[64];
    char name[256];
    int n;
    int block = 0;
    int total = 0;
    FILE *f;

    printf("file name: ");
    if (scanf("%255s", name) != 1) {
        printf("no file name given\n");
        return 1;
    }

    f = fopen(name, "rb");
    if (f == NULL) {
        printf("cannot open %s\n", name);
        return 1;
    }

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

    if (connect(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("connect failed\n");
        return 1;
    }

    {
        int one = 1;
        setsockopt(s, IPPROTO_TCP, TCP_NODELAY, (char *)&one, sizeof(one));
    }
    printf("connected to %s:%d\n", ip, PORT);

    send_msg(s, name);
    printf("sending %s\n", name);

    while ((n = (int)fread(buf, 1, sizeof(buf), f)) > 0) {
        len = htonl((unsigned int)n);
        if (send_all(s, &len, 4) < 0) {
            break;
        }
        if (send_all(s, buf, n) < 0) {
            break;
        }
        total += n;
        block++;

        if (recv_msg(s, ack, sizeof(ack)) < 0) {
            printf("no ack for block %d\n", block);
            break;
        }
        printf("sent block %d (%d bytes), ack: %s\n", block, n, ack);
    }

    len = htonl(0);
    send_all(s, &len, 4);
    fclose(f);
    printf("total sent: %d bytes in %d blocks\n", total, block);

    if (recv_msg(s, ack, sizeof(ack)) >= 0) {
        printf("server says: %s\n", ack);
    }

    sock_close(s);
    net_done();
    return 0;
}
