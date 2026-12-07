#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET sock_t;
typedef int addrlen_t;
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
typedef socklen_t addrlen_t;
#define BAD_SOCK (-1)
#define sock_close close
static void net_init(void) {}
static void net_done(void) {}
#endif

#define PORT 8083

int main(void)
{
    sock_t sock;
    struct sockaddr_in addr;
    struct sockaddr_in from;
    addrlen_t fromlen;
    char name[256];
    char path[300];
    char data[512];
    int opt = 1;
    int n;
    int total = 0;
    FILE *f;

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
    addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("bind failed on port %d\n", PORT);
        return 1;
    }

    printf("udp file server waiting on port %d\n", PORT);

    memset(&from, 0, sizeof(from));
    fromlen = sizeof(from);

    n = recvfrom(sock, name, sizeof(name) - 1, 0, (struct sockaddr *)&from, &fromlen);
    if (n <= 0) {
        printf("no file name received\n");
        return 1;
    }
    name[n] = '\0';

    snprintf(path, sizeof(path), "received_%s", name);
    f = fopen(path, "wb");
    if (f == NULL) {
        printf("cannot create %s\n", path);
        return 1;
    }
    printf("receiving file: %s\n", name);

    while (1) {
        n = recvfrom(sock, data, sizeof(data), 0, (struct sockaddr *)&from, &fromlen);
        if (n < 0) {
            break;
        }
        if (n == 0) {
            break;
        }
        fwrite(data, 1, n, f);
        total += n;
        printf("received %d bytes\n", n);
    }

    fclose(f);
    printf("file saved as %s (%d bytes)\n", path, total);
    printf("no ack sent back, udp has no acknowledgements\n");

    sock_close(sock);
    net_done();
    return 0;
}
