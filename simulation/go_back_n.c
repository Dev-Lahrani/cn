#include <stdio.h>
#include <stdlib.h>

#define FRAMES 8
#define WINDOW 4
#define LOSS 30
#define ROUNDS 60

int main(void)
{
    int base = 0;
    int round;
    int i;
    int end;
    int lost;
    int sent = 0;

    srand(11);

    printf("go back n, %d frames, window %d, loss chance %d%%\n\n", FRAMES, WINDOW, LOSS);

    for (round = 0; round < ROUNDS && base < FRAMES; round++) {
        end = base + WINDOW;
        if (end > FRAMES) {
            end = FRAMES;
        }

        printf("window [%d..%d]\n", base, end - 1);

        lost = -1;
        for (i = base; i < end; i++) {
            sent++;
            if (lost == -1 && (rand() % 100) < LOSS) {
                lost = i;
                printf("  frame %d sent, lost\n", i);
            } else if (lost != -1) {
                printf("  frame %d sent, discarded by receiver\n", i);
            } else {
                printf("  frame %d sent, ack %d back\n", i, i);
            }
        }

        if (lost == -1) {
            base = end;
            printf("  all acked, base moves to %d\n\n", base);
        } else {
            base = lost;
            printf("  timeout on %d, resending from there\n\n", lost);
        }
    }

    if (base >= FRAMES) {
        printf("all %d frames delivered in %d transmissions\n", FRAMES, sent);
    } else {
        printf("stopped after %d rounds, base still at %d\n", ROUNDS, base);
    }

    return 0;
}
