#include <iostream>
#include <string>

using std::cout;
using std::string;

static char parity(char a, char b, char c)
{
    int sum = (a - '0') + (b - '0') + (c - '0');

    return (sum % 2 == 0) ? '0' : '1';
}

static void show(const string &code)
{
    for (size_t i = 1; i < code.size(); i++) {
        cout << code[i] << (i + 1 < code.size() ? ' ' : '\n');
    }
}

int main()
{
    string data;

    cout << "enter 4 data bits: ";
    if (!(std::cin >> data)) {
        return 1;
    }
    if (data.size() != 4) {
        cout << "need exactly 4 bits\n";
        return 1;
    }
    for (char c : data) {
        if (c != '0' && c != '1') {
            cout << "only 0 and 1 allowed\n";
            return 1;
        }
    }

    string code(8, '0');
    code[3] = data[0];
    code[5] = data[1];
    code[6] = data[2];
    code[7] = data[3];

    code[1] = parity(code[3], code[5], code[7]);
    code[2] = parity(code[3], code[6], code[7]);
    code[4] = parity(code[5], code[6], code[7]);

    cout << "\nposition : 1 2 3 4 5 6 7\ncode     : ";
    show(code);

    int pos;
    cout << "\nflip which position (0 for none): ";
    if (!(std::cin >> pos)) {
        return 1;
    }

    if (pos >= 1 && pos <= 7) {
        code[pos] = (code[pos] == '1') ? '0' : '1';
        cout << "received : ";
        show(code);
    }

    int s1 = ((code[1] - '0') + (code[3] - '0') + (code[5] - '0') + (code[7] - '0')) % 2;
    int s2 = ((code[2] - '0') + (code[3] - '0') + (code[6] - '0') + (code[7] - '0')) % 2;
    int s4 = ((code[4] - '0') + (code[5] - '0') + (code[6] - '0') + (code[7] - '0')) % 2;

    int syndrome = s1 + (s2 * 2) + (s4 * 4);

    if (syndrome == 0) {
        cout << "no error found\n";
    } else {
        cout << "error at position " << syndrome << '\n';
        code[syndrome] = (code[syndrome] == '1') ? '0' : '1';
        cout << "corrected: ";
        show(code);
    }

    cout << "data bits: " << code[3] << ' ' << code[5] << ' '
         << code[6] << ' ' << code[7] << '\n';

    return 0;
}
