CXX ?= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -Isrc $(EXTRA)
HEADERS = $(wildcard src/*.hpp)

all: build/demo
	./build/demo

build/demo: demo.cpp $(HEADERS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@ -lsfml-graphics -lsfml-window -lsfml-system

build/tests: tests/tests.cpp $(HEADERS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

test: build/tests
	./build/tests

clean:
	rm -rf build

.PHONY: all test clean
