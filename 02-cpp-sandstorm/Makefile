# make            build the game (optimised, -O2)
# make run        build and play
# make slow       build the game with NO optimisation (-O0) as ./sandstorm-slow
# make race       time the same simulation at every optimisation level
#                 (its test programs go in build/, which is safe to delete by hand)
CXX      ?= g++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -O2
SDL      := $(shell pkg-config --cflags --libs sdl3)
SRC      := $(wildcard src/*.cpp)

sandstorm: $(SRC) $(wildcard src/*.hpp)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC) $(SDL)

run: sandstorm
	./sandstorm

sandstorm-slow: $(SRC) $(wildcard src/*.hpp)
	$(CXX) -std=c++20 -O0 -DBUILD_LABEL='"-O0 (no optimisation)"' -o $@ $(SRC) $(SDL)

slow: sandstorm-slow
	./sandstorm-slow

# Same source code, five compiler settings. Nothing else changes.
race:
	@mkdir -p build
	@echo "Simulating a 1280 x 720 world, half full:"
	@$(CXX) -std=c++20 -O0 -o build/race-O0 bench/race.cpp src/world.cpp && ./build/race-O0 "-O0"
	@$(CXX) -std=c++20 -O1 -o build/race-O1 bench/race.cpp src/world.cpp && ./build/race-O1 "-O1"
	@$(CXX) -std=c++20 -O2 -o build/race-O2 bench/race.cpp src/world.cpp && ./build/race-O2 "-O2"
	@$(CXX) -std=c++20 -O3 -o build/race-O3 bench/race.cpp src/world.cpp && ./build/race-O3 "-O3"
	@$(CXX) -std=c++20 -O3 -march=native -o build/race-native bench/race.cpp src/world.cpp && ./build/race-native "-O3 -march=native"

clean:
	rm -f sandstorm

.PHONY: run slow race clean
