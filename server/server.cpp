/*
 * receive()
 * send() ; echo
 */


#include <iostream>
#include "../transport/udp.h"

void ping_pong_rcv(Transport& transport) {
	char buf[8] = {};

	while (1) {
		if (transport.rx(buf, sizeof buf) > 0) {
			transport.tx(buf, sizeof buf);
		}
	}
}

int main(int argc, char* argv[]) {
	if (argc != 5) {
		std::cout << "./x local_addr local_port peer_addr peer_port\n";
		exit(1);
	}

	Transport transport = Transport(make_addr(argv[1], argv[2]), make_addr(argv[3], argv[4]));
	
	ping_pong_rcv(transport);

	return 0;
}
