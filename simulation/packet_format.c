#include <stdio.h>

static unsigned char frame[54] = {
    0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
    0x11, 0x22, 0x33, 0x44, 0x55, 0x66,
    0x08, 0x00,
    0x45, 0x00, 0x00, 0x28, 0x1c, 0x46, 0x40, 0x00,
    0x40, 0x06, 0x9b, 0x36, 0xc0, 0xa8, 0x01, 0x02,
    0xc0, 0xa8, 0x01, 0x01,
    0x04, 0xd2, 0x00, 0x50, 0x00, 0x00, 0x00, 0x01,
    0x00, 0x00, 0x00, 0x00, 0x50, 0x02, 0x20, 0x00,
    0x12, 0x34, 0x00, 0x00
};

static void mac(const char *label, int start)
{
    int i;

    printf("%-14s", label);
    for (i = 0; i < 6; i++) {
        printf("%02x", frame[start + i]);
        if (i < 5) {
            printf(":");
        }
    }
    printf("\n");
}

static void ip_addr(const char *label, int start)
{
    printf("%-14s%d.%d.%d.%d\n", label,
           frame[start], frame[start + 1], frame[start + 2], frame[start + 3]);
}

int main(void)
{
    int total;
    int ttl;
    int proto;
    int sport;
    int dport;
    unsigned int seq;

    printf("ethernet header\n");
    mac("destination", 0);
    mac("source", 6);
    printf("%-14s0x%02x%02x\n", "type", frame[12], frame[13]);
    printf("%-14s14 bytes\n\n", "header size");

    printf("ip header\n");
    printf("%-14s%d\n", "version", frame[14] >> 4);
    printf("%-14s%d bytes\n", "header length", (frame[14] & 0x0f) * 4);
    total = (frame[16] << 8) | frame[17];
    printf("%-14s%d\n", "total length", total);
    printf("%-14s0x%02x%02x\n", "packet id", frame[18], frame[19]);
    ttl = frame[22];
    proto = frame[23];
    printf("%-14s%d\n", "ttl", ttl);
    printf("%-14s%d", "protocol", proto);
    if (proto == 1) {
        printf(" (icmp)\n");
    } else if (proto == 6) {
        printf(" (tcp)\n");
    } else if (proto == 17) {
        printf(" (udp)\n");
    } else {
        printf("\n");
    }
    printf("%-14s0x%02x%02x\n", "checksum", frame[24], frame[25]);
    ip_addr("source", 26);
    ip_addr("destination", 30);
    printf("%-14s20 bytes\n\n", "header size");

    printf("tcp header\n");
    sport = (frame[34] << 8) | frame[35];
    dport = (frame[36] << 8) | frame[37];
    seq = ((unsigned int)frame[38] << 24) | ((unsigned int)frame[39] << 16) |
          ((unsigned int)frame[40] << 8) | frame[41];
    printf("%-14s%d\n", "source port", sport);
    printf("%-14s%d\n", "destination", dport);
    printf("%-14s%u\n", "sequence", seq);
    printf("%-14s%d bytes\n", "header length", (frame[46] >> 4) * 4);
    printf("%-14s0x%02x\n", "flags", frame[47]);

    if (frame[47] & 0x02) {
        printf("%-14syes\n", "syn");
    }
    if (frame[47] & 0x10) {
        printf("%-14syes\n", "ack");
    }
    if (frame[47] & 0x01) {
        printf("%-14syes\n", "fin");
    }

    printf("%-14s%d\n", "window", (frame[48] << 8) | frame[49]);
    printf("%-14s0x%02x%02x\n", "checksum", frame[50], frame[51]);
    printf("%-14s20 bytes\n\n", "header size");

    printf("udp header layout\n");
    printf("%-14s2 bytes\n", "source port");
    printf("%-14s2 bytes\n", "destination");
    printf("%-14s2 bytes\n", "length");
    printf("%-14s2 bytes\n", "checksum");
    printf("%-14s8 bytes\n", "total");

    return 0;
}
