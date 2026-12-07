#include <stdio.h>
#include <string.h>

static char parity(char a, char b, char c)
{
    int sum = (a - '0') + (b - '0') + (c - '0');

    return (sum % 2 == 0) ? '0' : '1';
}

static void show(char *code)
{
    printf("%c %c %c %c %c %c %c\n",
           code[1], code[2], code[3], code[4], code[5], code[6], code[7]);
}

int main(void)
{
    char data[8];
    char code[8];
    int pos;
    int i;
    int s1, s2, s4;

    printf("enter 4 data bits: ");
    if (scanf("%7s", data) != 1) {
        return 1;
    }

    if (strlen(data) != 4) {
        printf("need exactly 4 bits\n");
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (data[i] != '0' && data[i] != '1') {
            printf("only 0 and 1 allowed\n");
            return 1;
        }
    }

    code[3] = data[0];
    code[5] = data[1];
    code[6] = data[2];
    code[7] = data[3];

    code[1] = parity(code[3], code[5], code[7]);
    code[2] = parity(code[3], code[6], code[7]);
    code[4] = parity(code[5], code[6], code[7]);

    printf("\nposition : 1 2 3 4 5 6 7\n");
    printf("code     : ");
    show(code);

    printf("\nflip which position (0 for none): ");
    if (scanf("%d", &pos) != 1) {
        return 1;
    }

    if (pos >= 1 && pos <= 7) {
        code[pos] = (code[pos] == '1') ? '0' : '1';
        printf("received : ");
        show(code);
    }

    s1 = ((code[1] - '0') + (code[3] - '0') + (code[5] - '0') + (code[7] - '0')) % 2;
    s2 = ((code[2] - '0') + (code[3] - '0') + (code[6] - '0') + (code[7] - '0')) % 2;
    s4 = ((code[4] - '0') + (code[5] - '0') + (code[6] - '0') + (code[7] - '0')) % 2;

    pos = s1 + (s2 * 2) + (s4 * 4);

    if (pos == 0) {
        printf("no error found\n");
    } else {
        printf("error at position %d\n", pos);
        code[pos] = (code[pos] == '1') ? '0' : '1';
        printf("corrected: ");
        show(code);
    }

    printf("data bits: %c %c %c %c\n", code[3], code[5], code[6], code[7]);
    return 0;
}
