# Builds and runs the Urho3D-free math core tests:  cd core && make check
CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O1 -g
SRC = grid.cpp blocks.cpp environment.cpp
TESTS = tests/test_main.cpp tests/test_grid.cpp tests/test_blocks.cpp

core_tests: $(SRC) $(TESTS) $(wildcard *.h tests/*.h)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC) $(TESTS)

check: core_tests
	./core_tests

clean:
	rm -f core_tests
.PHONY: check clean
