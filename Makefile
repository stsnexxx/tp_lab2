CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -O2
sources := $(wildcard src/*.cpp)
headers := $(wildcard src/*.h)

.PHONY: all run
all: build/signs

build/signs: $(sources) $(headers)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(sources) -o $@

run: build/signs
	@./build/signs
