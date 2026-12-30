CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude

CORE_SRC = $(wildcard src/core/*.cpp src/model/*.cpp src/io/*.cpp src/sim/*.cpp)
UI_SRC = $(wildcard src/ui/*.cpp) src/main.cpp
TEST_SRC = $(wildcard tests/*.cpp)

all: sim tests

sim:
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE_SRC) $(UI_SRC) -o build/sim

tests:
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE_SRC) $(TEST_SRC) -o build/tests -lgtest -lgtest_main -pthread

test: tests
	./build/tests

run: sim
	./build/sim

clean:
	rm -rf build

.PHONY: all sim tests test run clean