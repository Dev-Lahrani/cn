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

int main(void)
{
    sock_t server, client;
    struct sockaddr_in addr;
    unsigned int len;
    char name[256];
    char path[300];
    char data[512];
    char ack[64];
    int opt = 1;
    int block = 0;
    int total = 0;
    FILE *f;

    net_init();

    server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == BAD_SOCK) {
        printf("socket creation failed\n");
        return 1;
    }
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    if (bind(server, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("bind failed on port %d\n", PORT);
        return 1;
    }
    if (listen(server, 5) < 0) {
        printf("listen failed\n");
        return 1;
    }

    printf("file server waiting on port %d\n", PORT);

    client = accept(server, NULL, NULL);
    if (client == BAD_SOCK) {
        printf("accept failed\n");
        return 1;
    }

    {
        int one = 1;
        setsockopt(client, IPPROTO_TCP, TCP_NODELAY, (char *)&one, sizeof(one));
    }

    if (recv_msg(client, name, sizeof(name)) < 0) {
        printf("no file name received\n");
        return 1;
    }

    snprintf(path, sizeof(path), "received_%s", name);
    f = fopen(path, "wb");
    if (f == NULL) {
        printf("cannot create %s\n", path);
        return 1;
    }
    printf("receiving file: %s\n", name);

    while (1) {
        if (recv_all(client, &len, 4) < 0) {
            break;
        }
        len = ntohl(len);
        if (len == 0) {
            break;
        }
        if (len > sizeof(data)) {
            break;
        }
        if (recv_all(client, data, (int)len) < 0) {
            break;
        }

        fwrite(data, 1, len, f);
        total += (int)len;
        block++;

        sprintf(ack, "block %d ok", block);
        send_msg(client, ack);
        printf("received block %d (%u bytes), ack sent\n", block, len);
    }

    fclose(f);
    printf("file saved as %s (%d bytes)\n", path, total);

    send_msg(client, "File received OK");
    printf("final ack sent\n");

    sock_close(client);
    sock_close(server);
    net_done();
    return 0;
}
