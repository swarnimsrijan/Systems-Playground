CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
LDFLAGS = -lboost_system -lpthread

TARGETS = polling_server polling_client

all: $(TARGETS)

polling_server: polling_server.cpp
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

polling_client: polling_client.cpp
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -f $(TARGETS)
