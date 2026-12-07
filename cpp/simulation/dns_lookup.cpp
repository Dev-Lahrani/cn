#include <iostream>
#include <map>
#include <string>

using std::cout;
using std::string;

static std::map<string, string> by_name;
static std::map<string, string> by_ip;

static void fill()
{
    by_name["google.com"] = "142.250.183.14";
    by_name["openai.com"] = "104.18.33.45";
    by_name["github.com"] = "140.82.112.4";
    by_name["localhost"] = "127.0.0.1";
    by_name["cloudflare.com"] = "104.16.132.229";
    by_name["wikipedia.org"] = "208.80.154.224";

    for (const auto &row : by_name) {
        by_ip[row.second] = row.first;
    }
}

static void name_to_ip(const string &name)
{
    auto it = by_name.find(name);

    if (it == by_name.end()) {
        cout << "no entry found for " << name << '\n';
    } else {
        cout << name << " resolves to " << it->second << '\n';
    }
}

static void ip_to_name(const string &ip)
{
    auto it = by_ip.find(ip);

    if (it == by_ip.end()) {
        cout << "no entry found for " << ip << '\n';
    } else {
        cout << ip << " belongs to " << it->second << '\n';
    }
}

int main()
{
    fill();

    cout << "DNS lookup\n";
    cout << "1. name to ip\n";
    cout << "2. ip to name\n";
    cout << "3. show table\n";
    cout << "4. exit\n";

    int choice = 0;
    string input;

    while (true) {
        cout << "\nchoice: ";
        if (!(std::cin >> choice)) {
            break;
        }

        if (choice == 1) {
            cout << "enter host name: ";
            std::cin >> input;
            name_to_ip(input);
        } else if (choice == 2) {
            cout << "enter ip address: ";
            std::cin >> input;
            ip_to_name(input);
        } else if (choice == 3) {
            for (const auto &row : by_name) {
                cout << row.first << "  ->  " << row.second << '\n';
            }
        } else if (choice == 4) {
            break;
        } else {
            cout << "invalid choice\n";
        }
    }

    cout << "bye\n";

    return 0;
}
