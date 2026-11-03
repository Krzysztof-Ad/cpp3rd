CXX = g++

CXXFLAGS = -Wall -Wextra -O2 -std=c++23

TARGETS = trains_example

.PHONY: all clean

all: $(TARGETS)

trains_example: trains_example.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -f $(TARGETS) $(OBJS)
