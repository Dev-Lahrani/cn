# Computer Networks Lab

C programs for the Computer Networks practical list, plus a C++ version of
every one of them in `cpp/` that is shorter and easier to read. The socket
programs use the Berkeley socket calls and compile on both Linux and Windows
(Winsock), the rest need no network at all.

## Build

Linux or MinGW:

    make

The C++ versions:

    make -C cpp

On Windows link Winsock:

    gcc sockets\tcp_hello_server.c -o server.exe -lws2_32
    gcc sockets\tcp_hello_client.c -o client.exe -lws2_32

    g++ cpp\sockets\tcp_hello_server.cpp -o server.exe -lws2_32
    g++ cpp\sockets\tcp_hello_client.cpp -o client.exe -lws2_32

Every socket program accepts the peer IP as the first argument, for example
`./tcp_hello_client 192.168.1.5`. Without an argument it uses 127.0.0.1.

## C and C++ versions

`cpp/` holds the same 21 programs written the C++ way: `std::string` instead of
char buffers, `std::cin` and `std::cout` instead of printf and scanf,
`std::thread` instead of pthread or CreateThread, `std::map` for the DNS table,
and `std::istringstream` for parsing the calculator input. The platform
boilerplate lives once in `cpp/sockets/net.h` instead of being copied into
every file.

Both versions speak the same wire protocol and use the same ports, so a C
client can talk to a C++ server and the other way round. Only run one at a
time, since they bind the same ports.

## Ports

| Program | Port |
|---|---|
| tcp hello | 8080 |
| tcp file transfer | 8081 |
| tcp calculator | 8082 |
| udp file transfer | 8083 |
| tcp chat | 8084 |
| udp chat | 8085 server, 8086 client |

Start the server first, then the client, in two terminals.

## Experiment list

| Experiment | File |
|---|---|
| 1 line coding | simulation/line_coding.c |
| 2 network commands | shell commands, no code needed |
| 2b switch and router config | Cisco Packet Tracer |
| 3/4 hamming code | simulation/hamming.c |
| 4/5 crc | simulation/crc.c |
| 5 one bit arq | simulation/stop_and_wait.c |
| 6 go back n | simulation/go_back_n.c |
| 7 selective repeat | simulation/selective_repeat.c |
| 8 ospf | Cisco Packet Tracer |
| 9 rip | Cisco Packet Tracer |
| 10a say hello tcp | sockets/tcp_hello_server.c, tcp_hello_client.c |
| 10b file transfer tcp | sockets/tcp_file_server.c, tcp_file_client.c |
| 11a calculator arithmetic | sockets/tcp_calc_server.c, tcp_calc_client.c |
| 11b calculator trigonometry | same files as 11a |
| 12a audio transfer | same files as 10b, give the audio file name |
| 12b video transfer | same files as 10b, give the video file name |
| 13 udp file transfer | sockets/udp_file_server.c, udp_file_client.c |
| 14 packet formats | simulation/packet_format.c, plus Wireshark |
| 15 subnetting | simulation/subnetting.c |
| 16 dns lookup | simulation/dns_lookup.c |
| 17 packet formats wired | simulation/packet_format.c, plus Wireshark |
| 18 multithreaded chat tcp | sockets/chat_tcp_server.c, chat_tcp_client.c |
| 19 multithreaded chat udp | sockets/chat_udp_server.c, chat_udp_client.c |

## How the socket calls fit together

Server: socket, bind, listen, accept, recv, send, close.

Client: socket, connect, send, recv, close.

The TCP three way handshake happens inside connect on the client and inside
accept on the server. It is done by the operating system, not by the program.

## File transfer protocol

The sender writes a four byte length in network order before every block, so
the receiver always knows how many bytes to expect. A length of zero means end
of file. TCP is a byte stream, not a message stream, so it does not keep
message boundaries by itself.

## Reliability

TCP programs send an acknowledgement for every message or block and the sender
prints it before moving on. That is an application level ACK, on top of the
transport level ACKs the operating system already exchanges. It is there so the
exchange is visible on screen.

UDP programs send no acknowledgement at all. UDP is connectionless and does not
guarantee delivery, so there is nothing to acknowledge. The receiver simply
writes whatever datagrams arrive.

TCP_NODELAY is set on every TCP socket. Without it Nagle's algorithm holds the
small ACK packets back and each round trip costs about 40 ms.

## Sample runs

    ./simulation/line_coding
    1011001

    ./simulation/crc
    1101
    1011

    ./simulation/hamming
    1011
    3

    ./simulation/subnetting
    192.168.1.0/24
    26
