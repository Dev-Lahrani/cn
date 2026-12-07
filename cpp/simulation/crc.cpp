#include <iostream>
#include <string>

using std::cout;
using std::string;

static string remainder(const string &msg, const string &gen)
{
    string work = msg;
    size_t glen = gen.size();

    for (size_t i = 0; i + glen <= work.size(); i++) {
        if (work[i] == '1') {
            for (size_t j = 0; j < glen; j++) {
                work[i + j] = (work[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }

    return work.substr(work.size() - (glen - 1));
}

int main()
{
    string data;
    string gen;

    cout << "data bits      : ";
    if (!(std::cin >> data)) {
        return 1;
    }
    cout << "generator bits : ";
    if (!(std::cin >> gen)) {
        return 1;
    }

    if (gen.size() < 2) {
        cout << "generator must have at least 2 bits\n";
        return 1;
    }
    if (gen[0] != '1') {
        cout << "generator must start with 1\n";
        return 1;
    }
    for (char c : data) {
        if (c != '0' && c != '1') {
            cout << "data must be only 0 and 1\n";
            return 1;
        }
    }

    size_t zeros = gen.size() - 1;
    string padded = data + string(zeros, '0');
    string crc = remainder(padded, gen);
    string codeword = data + crc;

    cout << "\ndata           : " << data << '\n';
    cout << "generator      : " << gen << '\n';
    cout << "zeros appended : " << zeros << '\n';
    cout << "dividend       : " << padded << '\n';
    cout << "crc remainder  : " << crc << '\n';
    cout << "codeword sent  : " << codeword << '\n';

    string check = remainder(codeword, gen);

    cout << "\ncheck at receiver: remainder " << check << '\n';
    cout << (check.find('1') == string::npos ? "result: no error detected\n"
                                            : "result: error detected\n");

    return 0;
}
