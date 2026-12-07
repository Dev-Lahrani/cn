CXX = g++
CXXFLAGS = -Wall -Wextra -O2
THREADS = -pthread

SOCKET_PROGS = tcp_hello_server tcp_hello_client \
               tcp_file_server tcp_file_client \
               tcp_calc_server tcp_calc_client \
               udp_file_server udp_file_client \
               chat_tcp_server chat_tcp_client \
               chat_udp_server chat_udp_client

SIM_PROGS = line_coding crc hamming stop_and_wait go_back_n \
            selective_repeat packet_format subnetting dns_lookup

BINS = $(addprefix sockets/,$(SOCKET_PROGS)) $(addprefix simulation/,$(SIM_PROGS))

all: $(BINS)

$(BINS): %: %.cpp
	$(CXX) $(CXXFLAGS) $(THREADS) -o $@ $<

clean:
	rm -f $(BINS)

.PHONY: all clean
