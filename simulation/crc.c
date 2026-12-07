#include <stdio.h>
#include <string.h>

static void remainder_of(const char *msg, const char *gen, char *out)
{
    char work[256];
    int glen = (int)strlen(gen);
    int n = glen - 1;
    int dlen = (int)strlen(msg) - n;
    int i, j;

    strcpy(work, msg);

    for (i = 0; i < dlen; i++) {
        if (work[i] == '1') {
            for (j = 0; j < glen; j++) {
                work[i + j] = (work[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }

    for (i = 0; i < n; i++) {
        out[i] = work[dlen + i];
    }
    out[n] = '\0';
}

int main(void)
{
    char data[128];
    char gen[32];
    char padded[256];
    char crc[32];
    char codeword[256];
    char check[32];
    int n, i, len;

    printf("data bits      : ");
    if (scanf("%127s", data) != 1) {
        return 1;
    }
    printf("generator bits : ");
    if (scanf("%31s", gen) != 1) {
        return 1;
    }

    len = (int)strlen(data);
    n = (int)strlen(gen) - 1;

    if (n < 1) {
        printf("generator must have at least 2 bits\n");
        return 1;
    }
    if (gen[0] != '1') {
        printf("generator must start with 1\n");
        return 1;
    }
    for (i = 0; i < len; i++) {
        if (data[i] != '0' && data[i] != '1') {
            printf("data must be only 0 and 1\n");
            return 1;
        }
    }

    strcpy(padded, data);
    for (i = 0; i < n; i++) {
        strcat(padded, "0");
    }

    remainder_of(padded, gen, crc);

    strcpy(codeword, data);
    strcat(codeword, crc);

    printf("\ndata           : %s\n", data);
    printf("generator      : %s\n", gen);
    printf("zeros appended : %d\n", n);
    printf("dividend       : %s\n", padded);
    printf("crc remainder  : %s\n", crc);
    printf("codeword sent  : %s\n", codeword);

    remainder_of(codeword, gen, check);
    printf("\ncheck at receiver: remainder %s\n", check);
    if (strspn(check, "0") == strlen(check)) {
        printf("result: no error detected\n");
    } else {
        printf("result: error detected\n");
    }

    return 0;
}
