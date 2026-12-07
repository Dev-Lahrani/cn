#include <iostream>
#include <string>

using std::cout;
using std::string;

int main()
{
    string bits;

    cout << "enter bits (example 1011001): ";
    if (!(std::cin >> bits) || bits.empty()) {
        return 1;
    }

    for (char c : bits) {
        if (c != '0' && c != '1') {
            cout << "only 0 and 1 allowed\n";
            return 1;
        }
    }

    cout << "\nbits         : ";
    for (char c : bits) {
        cout << c << ' ';
    }
    cout << "\n\n";

    cout << "unipolar nrz : ";
    for (char c : bits) {
        cout << (c == '1' ? "++" : "  ");
    }
    cout << '\n';

    cout << "polar nrz    : ";
    for (char c : bits) {
        cout << (c == '1' ? "++" : "--");
    }
    cout << '\n';

    cout << "nrzi         : ";
    char level = '+';
    for (char c : bits) {
        if (c == '1') {
            level = (level == '+') ? '-' : '+';
        }
        cout << level << level;
    }
    cout << '\n';

    cout << "bipolar ami  : ";
    char next = '+';
    for (char c : bits) {
        if (c == '1') {
            cout << next << next;
            next = (next == '+') ? '-' : '+';
        } else {
            cout << "  ";
        }
    }
    cout << '\n';

    cout << "manchester   : ";
    for (char c : bits) {
        cout << (c == '1' ? "-+" : "+-");
    }
    cout << '\n';

    cout << "diff manch   : ";
    level = '-';
    for (char c : bits) {
        if (c == '0') {
            level = (level == '+') ? '-' : '+';
        }
        cout << level << level;
        level = (level == '+') ? '-' : '+';
    }
    cout << '\n';

    return 0;
}
