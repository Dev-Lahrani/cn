#include <iostream>
#include <random>
#include <vector>

using std::cout;

int main()
{
    const int FRAMES = 8;
    const int WINDOW = 4;
    const int LOSS = 30;
    const int ROUNDS = 60;

    std::mt19937 rng(13);
    std::uniform_int_distribution<int> roll(0, 99);
    std::vector<char> acked(FRAMES, 0);

    int base = 0;
    int sent = 0;
    int resends = 0;

    cout << "selective repeat, " << FRAMES << " frames, window " << WINDOW
         << ", loss chance " << LOSS << "%\n\n";

    for (int round = 0; round < ROUNDS && base < FRAMES; round++) {
        int end = base + WINDOW;
        if (end > FRAMES) {
            end = FRAMES;
        }

        cout << "window [" << base << ".." << end - 1 << "]\n";

        int lost = -1;

        for (int i = base; i < end; i++) {
            if (acked[i]) {
                continue;
            }

            sent++;

            if (lost == -1 && roll(rng) < LOSS) {
                lost = i;
                cout << "  frame " << i << " sent, lost\n";
            } else {
                acked[i] = 1;
                cout << "  frame " << i << " sent, ack " << i << " back\n";
            }
        }

        while (base < FRAMES && acked[base]) {
            base++;
        }

        if (lost != -1) {
            resends++;
            cout << "  only frame " << lost << " is resent, base now " << base << "\n\n";
        } else {
            cout << "  window slides to " << base << "\n\n";
        }
    }

    if (base >= FRAMES) {
        cout << "all " << FRAMES << " frames delivered in " << sent
             << " transmissions, " << resends << " resend rounds\n";
    } else {
        cout << "stopped after " << ROUNDS << " rounds, base still at " << base << '\n';
    }

    return 0;
}
