#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
typedef SOCKET sock_t;
#define BAD_SOCK INVALID_SOCKET
#define sock_close closesocket
#define THREAD_ENTRY DWORD WINAPI
#define THREAD_ARG LPVOID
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
#include <pthread.h>
typedef int sock_t;
#define BAD_SOCK (-1)
#define sock_close close
#define THREAD_ENTRY void *
#define THREAD_ARG void *
static void net_init(void) {}
static void net_done(void) {}
#endif

#define PORT 8084

static sock_t peer;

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

static void send_line(const char *text)
{
    char out[1100];

    out[0] = 'D';
    snprintf(out + 1, sizeof(out) - 1, "%s", text);
    send_msg(peer, out);
}

static THREAD_ENTRY reader(THREAD_ARG arg)
{
    char buf[1200];

    (void)arg;
    while (recv_msg(peer, buf, sizeof(buf)) >= 0) {
        if (buf[0] == 'A') {
            printf("  ack received\n");
            fflush(stdout);
            continue;
        }
        printf("peer: %s", buf + 1);
        fflush(stdout);
        send_msg(peer, "A");
        if (strncmp(buf + 1, "bye", 3) == 0) {
            break;
        }
    }

    printf("peer left\n");
    exit(0);
}

int main(void)
{
    sock_t server, client;
    struct sockaddr_in addr;
    char buf[1024];
    int opt = 1;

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

    printf("chat server waiting on port %d\n", PORT);

    client = accept(server, NULL, NULL);
    if (client == BAD_SOCK) {
        printf("accept failed\n");
        return 1;
    }

    {
        int one = 1;
        setsockopt(client, IPPROTO_TCP, TCP_NODELAY, (char *)&one, sizeof(one));
    }
    printf("client connected, type bye to leave\n");
    peer = client;

#ifdef _WIN32
    CreateThread(NULL, 0, reader, NULL, 0, NULL);
#else
    {
        pthread_t t;
        pthread_create(&t, NULL, reader, NULL);
        pthread_detach(t);
    }
#endif

    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        send_line(buf);
        if (strncmp(buf, "bye", 3) == 0) {
            break;
        }
    }

    printf("chat ended\n");
    sock_close(client);
    sock_close(server);
    net_done();
    return 0;
}
