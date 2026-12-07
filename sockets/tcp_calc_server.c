#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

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

#define PORT 8082
#define PI 3.14159265358979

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
    char line[256];
    char op[32];
    char reply[64];
    char ack[300];
    double a, b, ans;
    int opt = 1;
    int found;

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

    printf("calculator server waiting on port %d\n", PORT);

    client = accept(server, NULL, NULL);
    if (client == BAD_SOCK) {
        printf("accept failed\n");
        return 1;
    }

    {
        int one = 1;
        setsockopt(client, IPPROTO_TCP, TCP_NODELAY, (char *)&one, sizeof(one));
    }

    while (1) {
        if (recv_msg(client, line, sizeof(line)) < 0) {
            break;
        }

        if (strcmp(line, "exit") == 0) {
            printf("client closed the connection\n");
            break;
        }

        printf("request: %s\n", line);

        snprintf(ack, sizeof(ack), "ACK %s", line);
        send_msg(client, ack);

        found = sscanf(line, "%31s %lf %lf", op, &a, &b);
        ans = 0.0;
        reply[0] = '\0';

        if (strcmp(op, "add") == 0 && found == 3) {
            ans = a + b;
        } else if (strcmp(op, "sub") == 0 && found == 3) {
            ans = a - b;
        } else if (strcmp(op, "mul") == 0 && found == 3) {
            ans = a * b;
        } else if (strcmp(op, "div") == 0 && found == 3 && b != 0.0) {
            ans = a / b;
        } else if (strcmp(op, "sin") == 0 && found >= 2) {
            ans = sin(a * PI / 180.0);
        } else if (strcmp(op, "cos") == 0 && found >= 2) {
            ans = cos(a * PI / 180.0);
        } else if (strcmp(op, "tan") == 0 && found >= 2) {
            ans = tan(a * PI / 180.0);
        } else {
            strcpy(reply, "Invalid input");
        }

        if (reply[0] == '\0') {
            sprintf(reply, "%.4f", ans);
        }

        send_msg(client, reply);
        printf("reply: %s\n", reply);
    }

    sock_close(client);
    sock_close(server);
    net_done();
    return 0;
}
