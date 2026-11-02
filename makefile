CXX = g++

CXXFLAGS = -Wall -Wextra -O2 -std=c++23 trains_example.cpp -o trains_example

TARGETS = trains_example

OBJS = trains_example.o

.PHONY: all clean

all: $(TARGETS)

trains_example.o: trains_example.cpp
	$(CC) $(CXXLAGS) $< -o $@

trains_example: trains_example.o
	$(CXX) $^ -o $@

clean:
	rm -f $(TARGETS) $(OBJS)