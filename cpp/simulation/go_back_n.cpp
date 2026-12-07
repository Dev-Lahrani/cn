#include <iostream>
#include <random>

using std::cout;

int main()
{
    const int FRAMES = 8;
    const int WINDOW = 4;
    const int LOSS = 30;
    const int ROUNDS = 60;

    std::mt19937 rng(11);
    std::uniform_int_distribution<int> roll(0, 99);

    int base = 0;
    int sent = 0;

    cout << "go back n, " << FRAMES << " frames, window " << WINDOW
         << ", loss chance " << LOSS << "%\n\n";

    for (int round = 0; round < ROUNDS && base < FRAMES; round++) {
        int end = base + WINDOW;
        if (end > FRAMES) {
            end = FRAMES;
        }

        cout << "window [" << base << ".." << end - 1 << "]\n";

        int lost = -1;

        for (int i = base; i < end; i++) {
            sent++;

            if (lost == -1 && roll(rng) < LOSS) {
                lost = i;
                cout << "  frame " << i << " sent, lost\n";
            } else if (lost != -1) {
                cout << "  frame " << i << " sent, discarded by receiver\n";
            } else {
                cout << "  frame " << i << " sent, ack " << i << " back\n";
            }
        }

        if (lost == -1) {
            base = end;
            cout << "  all acked, base moves to " << base << "\n\n";
        } else {
            base = lost;
            cout << "  timeout on " << lost << ", resending from there\n\n";
        }
    }

    if (base >= FRAMES) {
        cout << "all " << FRAMES << " frames delivered in " << sent << " transmissions\n";
    } else {
        cout << "stopped after " << ROUNDS << " rounds, base still at " << base << '\n';
    }

    return 0;
}
