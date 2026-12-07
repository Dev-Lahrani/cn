#include <stdio.h>
#include <string.h>

static void unipolar(char *bits)
{
    int i;

    printf("unipolar nrz : ");
    for (i = 0; bits[i] != '\0'; i++) {
        printf("%s", bits[i] == '1' ? "++" : "  ");
    }
    printf("\n");
}

static void polar_nrz(char *bits)
{
    int i;

    printf("polar nrz    : ");
    for (i = 0; bits[i] != '\0'; i++) {
        printf("%s", bits[i] == '1' ? "++" : "--");
    }
    printf("\n");
}

static void nrzi(char *bits)
{
    int i;
    char level = '+';

    printf("nrzi         : ");
    for (i = 0; bits[i] != '\0'; i++) {
        if (bits[i] == '1') {
            level = (level == '+') ? '-' : '+';
        }
        printf("%c%c", level, level);
    }
    printf("\n");
}

static void bipolar(char *bits)
{
    int i;
    char next = '+';

    printf("bipolar ami  : ");
    for (i = 0; bits[i] != '\0'; i++) {
        if (bits[i] == '1') {
            printf("%c%c", next, next);
            next = (next == '+') ? '-' : '+';
        } else {
            printf("  ");
        }
    }
    printf("\n");
}

static void manchester(char *bits)
{
    int i;

    printf("manchester   : ");
    for (i = 0; bits[i] != '\0'; i++) {
        printf("%s", bits[i] == '1' ? "-+" : "+-");
    }
    printf("\n");
}

static void diff_manchester(char *bits)
{
    int i;
    char level = '-';

    printf("diff manch   : ");
    for (i = 0; bits[i] != '\0'; i++) {
        if (bits[i] == '0') {
            level = (level == '+') ? '-' : '+';
        }
        printf("%c%c", level, level);
        level = (level == '+') ? '-' : '+';
    }
    printf("\n");
}

int main(void)
{
    char bits[64];
    int i;
    int len;

    printf("enter bits (example 1011001): ");
    if (scanf("%63s", bits) != 1) {
        return 1;
    }

    len = (int)strlen(bits);
    for (i = 0; i < len; i++) {
        if (bits[i] != '0' && bits[i] != '1') {
            printf("only 0 and 1 allowed\n");
            return 1;
        }
    }

    printf("\nbits         : ");
    for (i = 0; i < len; i++) {
        printf("%c ", bits[i]);
    }
    printf("\n\n");

    unipolar(bits);
    polar_nrz(bits);
    nrzi(bits);
    bipolar(bits);
    manchester(bits);
    diff_manchester(bits);

    return 0;
}
