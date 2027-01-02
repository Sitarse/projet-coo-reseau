CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
LDFLAGS =

ifeq ($(shell uname -s),Darwin)
    CXXFLAGS += -I/opt/homebrew/include
    LDFLAGS += -L/opt/homebrew/lib
endif

CORE_SRC = $(wildcard src/core/*.cpp src/model/*.cpp src/io/*.cpp src/sim/*.cpp)
UI_SRC = $(wildcard src/ui/*.cpp) src/main.cpp
TEST_SRC = src/ui/TreeLayout.cpp $(wildcard tests/*.cpp tests/*/*.cpp)
SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-system

all: sim tests

sim:
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE_SRC) $(UI_SRC) -o build/sim $(LDFLAGS) $(SFML_LIBS)

tests:
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE_SRC) $(TEST_SRC) -o build/tests $(LDFLAGS) -lgtest -lgtest_main -pthread

test: tests
	./build/tests

run: sim
	./build/sim

clean:
	rm -rf build

.PHONY: all sim tests test run clean