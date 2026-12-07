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
typedef int sock_t;
#define BAD_SOCK (-1)
#define sock_close close
static void net_init(void) {}
static void net_done(void) {}
#endif

#define PORT 8083

int main(int argc, char **argv)
{
    sock_t sock;
    struct sockaddr_in addr;
    const char *ip = (argc > 1) ? argv[1] : "127.0.0.1";
    char name[256];
    char data[512];
    int n;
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

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == BAD_SOCK) {
        printf("socket creation failed\n");
        return 1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = inet_addr(ip);

    sendto(sock, name, (int)strlen(name), 0, (struct sockaddr *)&addr, sizeof(addr));
    printf("sending %s to %s:%d\n", name, ip, PORT);

    while ((n = (int)fread(data, 1, sizeof(data), f)) > 0) {
        sendto(sock, data, n, 0, (struct sockaddr *)&addr, sizeof(addr));
        total += n;
        printf("sent %d bytes\n", n);
    }

    sendto(sock, data, 0, 0, (struct sockaddr *)&addr, sizeof(addr));
    fclose(f);
    printf("total sent: %d bytes\n", total);
    printf("not waiting for any ack, udp does not guarantee delivery\n");

    sock_close(sock);
    net_done();
    return 0;
}
