#include <iostream>
#include <random>

using std::cout;

int main()
{
    const int FRAMES = 5;
    const int LOSS = 30;
    const int MAX_TRIES = 20;

    std::mt19937 rng(7);
    std::uniform_int_distribution<int> roll(0, 99);

    int sent = 0;

    cout << "stop and wait arq, " << FRAMES << " frames, loss chance " << LOSS << "%\n\n";

    for (int i = 0; i < FRAMES; i++) {
        int tries = 0;

        while (tries < MAX_TRIES) {
            tries++;
            sent++;

            if (roll(rng) < LOSS) {
                cout << "frame " << i << " lost, timeout, sending again\n";
                continue;
            }
            cout << "frame " << i << " reached receiver, ack " << i << " sent\n";

            if (roll(rng) < LOSS) {
                cout << "ack " << i << " lost, timeout, sending frame " << i << " again\n";
                continue;
            }

            cout << "ack " << i << " received, window moves on\n\n";
            break;
        }

        if (tries >= MAX_TRIES) {
            cout << "gave up on frame " << i << '\n';
            return 1;
        }
    }

    cout << "all " << FRAMES << " frames delivered in " << sent << " transmissions\n";

    return 0;
}
