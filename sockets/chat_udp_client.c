#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
typedef SOCKET sock_t;
typedef int addrlen_t;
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
#include <pthread.h>
typedef int sock_t;
typedef socklen_t addrlen_t;
#define BAD_SOCK (-1)
#define sock_close close
#define THREAD_ENTRY void *
#define THREAD_ARG void *
static void net_init(void) {}
static void net_done(void) {}
#endif

#define MY_PORT 8086
#define PEER_PORT 8085

static sock_t sock;
static struct sockaddr_in peer;

static THREAD_ENTRY reader(THREAD_ARG arg)
{
    char buf[1024];
    struct sockaddr_in from;
    addrlen_t fromlen;
    int n;

    (void)arg;
    while (1) {
        memset(&from, 0, sizeof(from));
        fromlen = sizeof(from);
        n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (struct sockaddr *)&from, &fromlen);
        if (n <= 0) {
            continue;
        }
        buf[n] = '\0';
        printf("peer: %s", buf);
        fflush(stdout);
        if (strncmp(buf, "bye", 3) == 0) {
            break;
        }
    }

    printf("peer left\n");
    exit(0);
}

int main(int argc, char **argv)
{
    struct sockaddr_in addr;
    const char *ip = (argc > 1) ? argv[1] : "127.0.0.1";
    char buf[1024];
    int opt = 1;

    net_init();

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == BAD_SOCK) {
        printf("socket creation failed\n");
        return 1;
    }
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(MY_PORT);

    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("bind failed on port %d\n", MY_PORT);
        return 1;
    }

    memset(&peer, 0, sizeof(peer));
    peer.sin_family = AF_INET;
    peer.sin_port = htons(PEER_PORT);
    peer.sin_addr.s_addr = inet_addr(ip);

    printf("udp chat client on %d, peer %s:%d\n", MY_PORT, ip, PEER_PORT);
    printf("type bye to leave\n");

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
        sendto(sock, buf, (int)strlen(buf), 0, (struct sockaddr *)&peer, sizeof(peer));
        if (strncmp(buf, "bye", 3) == 0) {
            break;
        }
    }

    printf("chat ended\n");
    sock_close(sock);
    net_done();
    return 0;
}
