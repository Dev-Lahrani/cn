#include <cstdio>
#include <iostream>
#include <string>

using std::cout;
using std::string;

static unsigned int make_mask(int prefix)
{
    if (prefix == 0) {
        return 0;
    }

    return 0xffffffffu << (32 - prefix);
}

static string dotted(unsigned int ip)
{
    return std::to_string((ip >> 24) & 255) + "." +
           std::to_string((ip >> 16) & 255) + "." +
           std::to_string((ip >> 8) & 255) + "." +
           std::to_string(ip & 255);
}

int main()
{
    string line;

    cout << "enter network (example 192.168.1.0/24): ";
    if (!(std::cin >> line)) {
        return 1;
    }

    int a, b, c, d, base_prefix;

    if (std::sscanf(line.c_str(), "%d.%d.%d.%d/%d", &a, &b, &c, &d, &base_prefix) != 5) {
        cout << "bad input\n";
        return 1;
    }
    if (base_prefix < 0 || base_prefix > 32) {
        cout << "prefix must be 0 to 32\n";
        return 1;
    }

    int new_prefix;
    cout << "enter new prefix (bigger than " << base_prefix << "): ";
    if (!(std::cin >> new_prefix)) {
        return 1;
    }
    if (new_prefix < base_prefix || new_prefix > 32) {
        cout << "new prefix must be between " << base_prefix << " and 32\n";
        return 1;
    }

    unsigned int ip = ((unsigned int)a << 24) | ((unsigned int)b << 16) |
                      ((unsigned int)c << 8) | (unsigned int)d;
    unsigned int mask = make_mask(base_prefix);
    unsigned int network = ip & mask;
    unsigned int broadcast = network | ~mask;

    cout << '\n';
    cout << "address       " << dotted(ip) << '\n';
    cout << "subnet mask   " << dotted(mask) << '\n';
    cout << "network       " << dotted(network) << '\n';
    cout << "broadcast     " << dotted(broadcast) << '\n';
    cout << "hosts         " << broadcast - network - 1 << "\n\n";

    unsigned int count = 1u << (new_prefix - base_prefix);
    unsigned int block = 1u << (32 - new_prefix);

    if (count > 256) {
        cout << "that is " << count << " subnets, too many to print\n";
        return 0;
    }

    cout << "no   network          first host       last host        broadcast        hosts\n";

    for (unsigned int i = 0; i < count; i++) {
        unsigned int net = network + (i * block);
        unsigned int last = net + block - 1;

        cout << i + 1;
        cout << string(i + 1 < 10 ? 4 : 3, ' ');
        cout << dotted(net) << string(17 - dotted(net).size(), ' ');
        cout << dotted(net + 1) << string(17 - dotted(net + 1).size(), ' ');
        cout << dotted(last - 1) << string(17 - dotted(last - 1).size(), ' ');
        cout << dotted(last) << string(17 - dotted(last).size(), ' ');
        cout << block - 2 << '\n';
    }

    return 0;
}
