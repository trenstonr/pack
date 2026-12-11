/* while()
 *
 * t0 = now()
 * send()
 * recv()
 * t1 = now()
 */

#include "../transport/udp.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <vector>
#include <cstring>
#include <unistd.h>

#define CYCLES 1000u

std::vector<double> ping_pong(Transport& transport, uint64_t iterations) {
	std::vector<double> latencies(CYCLES);
	char buf[8] = {};

	for (uint64_t i = 0; i < iterations; ++i) {
		std::memcpy(buf, &i, sizeof i);

		auto t0 = std::chrono::steady_clock::now();
		transport.tx(buf, sizeof buf);
		ssize_t rx_ret = transport.rx(buf, sizeof buf);
		getppid();
		auto t1 = std::chrono::steady_clock::now();

		uint64_t seq;
		std::memcpy(&seq, &buf, sizeof seq);

		if (rx_ret < 1) { // invalid rx
			latencies[i] = -1;
			continue;
		} else if (seq != i) { // out of sequence packet
			latencies[i] = -2;
			continue;
		}

		latencies[i] = static_cast<double>(std::chrono::duration<double>{t1 - t0}.count());
	}

	return latencies;
}


// argv: local_addr, local_port, peer_addr, peer_port
int main(int argc, char* argv[]) {
	if (argc != 5) {
		std::cout << "./x local_addr local_port peer_addr peer_port\n";
		exit(1);
	}

	Transport transport = Transport(make_addr(argv[1], argv[2]), make_addr(argv[3], argv[4]));
	
	auto latencies = ping_pong(transport, CYCLES);

	for (uint64_t i = 0; i < CYCLES; ++i) {
		std::cout << std::setw(6) << i << ": ";
		if (latencies[i] < 0)
			std::cout << static_cast<int>(latencies[i]) << '\n';
		else
			std::cout << std::fixed << std::setprecision(10) << latencies[i] << '\n';
	}	

	return 0;
}
