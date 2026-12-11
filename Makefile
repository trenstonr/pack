CXX      := g++
CXXFLAGS := -Wall -Wextra -std=c++17
CPPFLAGS := -Itransport -MMD -MP

CLIENT_OBJS := client/client.o transport/udp.o
SERVER_OBJS := server/server.o transport/udp.o
OBJS        := $(sort $(CLIENT_OBJS) $(SERVER_OBJS))

.PHONY: all clean
all: client_bin server_bin

client_bin: $(CLIENT_OBJS)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

server_bin: $(SERVER_OBJS)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

%.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f client_bin server_bin $(OBJS) $(OBJS:.o=.d)
