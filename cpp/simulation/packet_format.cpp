#include <iostream>
#include <string>

using std::cout;
using std::string;

static const unsigned char frame[54] = {
    0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
    0x11, 0x22, 0x33, 0x44, 0x55, 0x66,
    0x08, 0x00,
    0x45, 0x00, 0x00, 0x28, 0x1c, 0x46, 0x40, 0x00,
    0x40, 0x06, 0x9b, 0x36, 0xc0, 0xa8, 0x01, 0x02,
    0xc0, 0xa8, 0x01, 0x01,
    0x04, 0xd2, 0x00, 0x50, 0x00, 0x00, 0x00, 0x01,
    0x00, 0x00, 0x00, 0x00, 0x50, 0x02, 0x20, 0x00,
    0x12, 0x34, 0x00, 0x00
};

static string hexbyte(unsigned char b)
{
    static const char *digits = "0123456789abcdef";

    return string(1, digits[b >> 4]) + string(1, digits[b & 15]);
}

static string mac(int start)
{
    string out;

    for (int i = 0; i < 6; i++) {
        out += hexbyte(frame[start + i]);
        if (i < 5) {
            out += ':';
        }
    }

    return out;
}

static string ipv4(int start)
{
    return std::to_string(frame[start]) + "." +
           std::to_string(frame[start + 1]) + "." +
           std::to_string(frame[start + 2]) + "." +
           std::to_string(frame[start + 3]);
}

static int be16(int start)
{
    return (frame[start] << 8) | frame[start + 1];
}

int main()
{
    cout << "ethernet header\n";
    cout << "destination   " << mac(0) << '\n';
    cout << "source        " << mac(6) << '\n';
    cout << "type          0x" << hexbyte(frame[12]) << hexbyte(frame[13]) << '\n';
    cout << "header size   14 bytes\n\n";

    cout << "ip header\n";
    cout << "version       " << (frame[14] >> 4) << '\n';
    cout << "header length " << (frame[14] & 0x0f) * 4 << " bytes\n";
    cout << "total length  " << be16(16) << '\n';
    cout << "packet id     0x" << hexbyte(frame[18]) << hexbyte(frame[19]) << '\n';
    cout << "ttl           " << (int)frame[22] << '\n';

    int proto = frame[23];
    string name = "unknown";
    if (proto == 1) {
        name = "icmp";
    } else if (proto == 6) {
        name = "tcp";
    } else if (proto == 17) {
        name = "udp";
    }
    cout << "protocol      " << proto << " (" << name << ")\n";

    cout << "checksum      0x" << hexbyte(frame[24]) << hexbyte(frame[25]) << '\n';
    cout << "source        " << ipv4(26) << '\n';
    cout << "destination   " << ipv4(30) << '\n';
    cout << "header size   20 bytes\n\n";

    cout << "tcp header\n";
    cout << "source port   " << be16(34) << '\n';
    cout << "destination   " << be16(36) << '\n';

    unsigned int seq = ((unsigned int)frame[38] << 24) | ((unsigned int)frame[39] << 16) |
                       ((unsigned int)frame[40] << 8) | frame[41];
    cout << "sequence      " << seq << '\n';
    cout << "header length " << (frame[46] >> 4) * 4 << " bytes\n";
    cout << "flags         0x" << hexbyte(frame[47]) << '\n';

    if (frame[47] & 0x02) {
        cout << "syn           yes\n";
    }
    if (frame[47] & 0x10) {
        cout << "ack           yes\n";
    }
    if (frame[47] & 0x01) {
        cout << "fin           yes\n";
    }

    cout << "window        " << be16(48) << '\n';
    cout << "checksum      0x" << hexbyte(frame[50]) << hexbyte(frame[51]) << '\n';
    cout << "header size   20 bytes\n\n";

    cout << "udp header layout\n";
    cout << "source port   2 bytes\n";
    cout << "destination   2 bytes\n";
    cout << "length        2 bytes\n";
    cout << "checksum      2 bytes\n";
    cout << "total         8 bytes\n";

    return 0;
}
