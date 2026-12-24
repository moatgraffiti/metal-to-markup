// race.cpp: times the simulation with no window, so the only thing that
// differs between builds is how the compiler turned world.cpp into machine code.
// `make race` builds this once per optimisation level and runs them all.
#include "../src/world.hpp"
#include <chrono>
#include <cstdio>

int main(int argc, char** argv) {
    const char* label = argc > 1 ? argv[1] : "?";
    World w(1280, 720);
    for (int i = 0; i < 360; ++i) { w.rain(1280); w.step(); }   // fill about half the world

    int moving = 0;
    const int STEPS = 60;   // one second of game time
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < STEPS; ++i) moving = w.step();
    double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count() / STEPS;

    std::printf("  %-20s %7.2f ms per step   %6.0f max FPS   (%d particles)\n", label, ms, 1000 / ms, moving);
}
