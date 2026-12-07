#include <stdio.h>
#include <stdlib.h>

#define FRAMES 8
#define WINDOW 4
#define LOSS 30
#define ROUNDS 60

int main(void)
{
    int acked[FRAMES];
    int base = 0;
    int round;
    int i;
    int end;
    int lost;
    int sent = 0;
    int resends = 0;

    srand(13);

    for (i = 0; i < FRAMES; i++) {
        acked[i] = 0;
    }

    printf("selective repeat, %d frames, window %d, loss chance %d%%\n\n", FRAMES, WINDOW, LOSS);

    for (round = 0; round < ROUNDS && base < FRAMES; round++) {
        end = base + WINDOW;
        if (end > FRAMES) {
            end = FRAMES;
        }

        printf("window [%d..%d]\n", base, end - 1);

        lost = -1;
        for (i = base; i < end; i++) {
            if (acked[i]) {
                continue;
            }
            sent++;
            if (lost == -1 && (rand() % 100) < LOSS) {
                lost = i;
                printf("  frame %d sent, lost\n", i);
            } else {
                acked[i] = 1;
                printf("  frame %d sent, ack %d back\n", i, i);
            }
        }

        while (base < FRAMES && acked[base]) {
            base++;
        }

        if (lost != -1) {
            resends++;
            printf("  only frame %d is resent, base now %d\n\n", lost, base);
        } else {
            printf("  window slides to %d\n\n", base);
        }
    }

    if (base >= FRAMES) {
        printf("all %d frames delivered in %d transmissions, %d resend rounds\n",
               FRAMES, sent, resends);
    } else {
        printf("stopped after %d rounds, base still at %d\n", ROUNDS, base);
    }

    return 0;
}
