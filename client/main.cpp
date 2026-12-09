/* while()
 *
 * t0 = now()
 * send()
 * recv()
 * t1 = now()
 */

#include "../transport/udp.h"
#include <iostream>
#include <chrono>
#include <vector>
#include <cstring>

#define CYCLES 1000u

std::vector<uint64_t> ping_pong(Transport& transport, uint32_t iterations) {
	std::vector<uint64_t> latencies(CYCLES);
	char buf[8] = {};

	for (uint64_t i = 0; i < CYCLES; ++i) {
		std::memcpy(buf, &i, sizeof i);

		auto t0 = std::chrono::steady_clock::now();
		transport.tx(buf, sizeof buf);
		transport.rx(buf, sizeof buf);
		auto t1 = std::chrono::steady_clock::now();

		uint64_t j;
		std::memcpy((void*)j, &buf, sizeof buf);

		if (i != j) {
			latencies[i] = UINT64_MAX;
			continue;
		}

		latencies[i] = static_cast<uint64_t>(std::chrono::duration<double>{t1 - t0}.count());
	}

	return latencies;
}


// argv: local_addr, local_port, peer_addr, peer_port
int main(int argc, char* argv[]) {
	Transport transport = Transport(make_addr(argv[1], argv[2]), make_addr(argv[3], argv[4]));
	
	auto latencies = ping_pong(transport, CYCLES);

	for (int i = 0; i < CYCLES; ++i)
		std::cout << i << ": " << latencies[i] << '\n';

	return 0;
}
