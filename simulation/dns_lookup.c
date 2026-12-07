#include <stdio.h>
#include <string.h>

#define MAX 8

struct record {
    char name[64];
    char ip[32];
};

static struct record table[MAX] = {
    {"google.com", "142.250.183.14"},
    {"openai.com", "104.18.33.45"},
    {"github.com", "140.82.112.4"},
    {"localhost", "127.0.0.1"},
    {"cloudflare.com", "104.16.132.229"},
    {"wikipedia.org", "208.80.154.224"}
};

static int count = 6;

static void name_to_ip(char *name)
{
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(table[i].name, name) == 0) {
            printf("%s resolves to %s\n", name, table[i].ip);
            return;
        }
    }
    printf("no entry found for %s\n", name);
}

static void ip_to_name(char *ip)
{
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(table[i].ip, ip) == 0) {
            printf("%s belongs to %s\n", ip, table[i].name);
            return;
        }
    }
    printf("no entry found for %s\n", ip);
}

int main(void)
{
    char input[64];
    int choice;

    printf("DNS lookup\n");
    printf("1. name to ip\n");
    printf("2. ip to name\n");
    printf("3. show table\n");
    printf("4. exit\n");

    while (1) {
        printf("\nchoice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        if (choice == 1) {
            printf("enter host name: ");
            scanf("%63s", input);
            name_to_ip(input);
        } else if (choice == 2) {
            printf("enter ip address: ");
            scanf("%31s", input);
            ip_to_name(input);
        } else if (choice == 3) {
            int i;
            for (i = 0; i < count; i++) {
                printf("%-16s %s\n", table[i].name, table[i].ip);
            }
        } else if (choice == 4) {
            break;
        } else {
            printf("invalid choice\n");
        }
    }

    printf("bye\n");
    return 0;
}
