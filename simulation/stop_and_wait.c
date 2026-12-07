#include <stdio.h>
#include <stdlib.h>

#define FRAMES 5
#define LOSS 30
#define MAX_TRIES 20

int main(void)
{
    int i;
    int tries;
    int sent = 0;
    int frame_ok;
    int ack_ok;

    srand(7);

    printf("stop and wait arq, %d frames, loss chance %d%%\n\n", FRAMES, LOSS);

    for (i = 0; i < FRAMES; i++) {
        tries = 0;
        while (tries < MAX_TRIES) {
            tries++;
            sent++;
            frame_ok = (rand() % 100) >= LOSS;

            if (!frame_ok) {
                printf("frame %d lost, timeout, sending again\n", i);
                continue;
            }
            printf("frame %d reached receiver, ack %d sent\n", i, i);

            ack_ok = (rand() % 100) >= LOSS;
            if (!ack_ok) {
                printf("ack %d lost, timeout, sending frame %d again\n", i, i);
                continue;
            }

            printf("ack %d received, window moves on\n\n", i);
            break;
        }

        if (tries >= MAX_TRIES) {
            printf("gave up on frame %d\n", i);
            return 1;
        }
    }

    printf("all %d frames delivered in %d transmissions\n", FRAMES, sent);
    return 0;
}
