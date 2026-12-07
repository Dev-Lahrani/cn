#include <stdio.h>

static unsigned int to_int(int a, int b, int c, int d)
{
    return ((unsigned int)a << 24) | ((unsigned int)b << 16) |
           ((unsigned int)c << 8) | (unsigned int)d;
}

static unsigned int make_mask(int prefix)
{
    if (prefix == 0) {
        return 0;
    }
    return 0xffffffffu << (32 - prefix);
}

static void show_ip(const char *label, unsigned int ip)
{
    printf("%-14s%u.%u.%u.%u\n", label,
           (ip >> 24) & 255, (ip >> 16) & 255, (ip >> 8) & 255, ip & 255);
}

static void dotted(char *buf, unsigned int ip)
{
    sprintf(buf, "%u.%u.%u.%u",
            (ip >> 24) & 255, (ip >> 16) & 255, (ip >> 8) & 255, ip & 255);
}

int main(void)
{
    int a, b, c, d;
    int base_prefix;
    int new_prefix;
    unsigned int ip;
    unsigned int mask;
    unsigned int base;
    unsigned int block;
    unsigned int net;
    unsigned int bcast;
    unsigned int count;
    unsigned int step;
    unsigned int i;

    printf("enter network (example 192.168.1.0/24): ");
    if (scanf("%d.%d.%d.%d/%d", &a, &b, &c, &d, &base_prefix) != 5) {
        printf("bad input\n");
        return 1;
    }
    if (base_prefix < 0 || base_prefix > 32) {
        printf("prefix must be 0 to 32\n");
        return 1;
    }

    printf("enter new prefix (bigger than %d): ", base_prefix);
    if (scanf("%d", &new_prefix) != 1) {
        return 1;
    }
    if (new_prefix < base_prefix || new_prefix > 32) {
        printf("new prefix must be between %d and 32\n", base_prefix);
        return 1;
    }

    ip = to_int(a, b, c, d);
    mask = make_mask(base_prefix);
    base = ip & mask;

    printf("\n");
    show_ip("address", ip);
    show_ip("subnet mask", mask);
    show_ip("network", base);
    show_ip("broadcast", base | ~mask);
    printf("%-14s%u\n\n", "hosts", (base | ~mask) - base - 1);

    count = 1u << (new_prefix - base_prefix);
    block = 1u << (32 - new_prefix);

    if (count > 256) {
        printf("that is %u subnets, too many to print\n", count);
        return 0;
    }

    printf("%-4s %-16s %-16s %-16s %-16s %s\n",
           "no", "network", "first host", "last host", "broadcast", "hosts");

    for (i = 0; i < count; i++) {
        char net_s[20], first_s[20], last_s[20], bcast_s[20];

        step = i * block;
        net = base + step;
        bcast = net + block - 1;

        dotted(net_s, net);
        dotted(first_s, net + 1);
        dotted(last_s, bcast - 1);
        dotted(bcast_s, bcast);

        printf("%-4u %-16s %-16s %-16s %-16s %u\n",
               i + 1, net_s, first_s, last_s, bcast_s, block - 2);

        if (block < 4) {
            printf("subnet %u is too small for hosts\n", i + 1);
        }
    }

    return 0;
}
