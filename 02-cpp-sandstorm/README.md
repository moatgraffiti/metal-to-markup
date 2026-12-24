# Sandstorm: a falling-sand sandbox in C++

**Part 2 of [metal-to-markup](../README.md)**, a tour of today's most useful programming languages, from the hardware itself out to the web.

![Sandstorm's demo scene: sand sunk to the bottom of a lake, a slumped dune, and a wooden tower on fire](docs/demo.png)

## Why C++?

C++ is C plus powerful ways to organise big programs (classes, templates, the standard library) without giving up speed. Game engines (Unreal), browsers (Chrome), and graphics and audio tools are written in it. Anything that has to do a lot of work 60 times a second is C++ territory.

Sandstorm shows exactly that: a world of up to **3.7 million cells**, every one checked every frame, at full frame rate on one CPU core.

## Play

Paint with the mouse and watch the materials interact.

| Key | Does |
|---|---|
| **Left / right mouse** | Paint / erase |
| **1–5** | Material: sand, water, stone, fire, wood |
| **D** | Load the demo scene |
| **S** | Stress rain: pours sand and water across the whole top edge |
| **[ ]** | World size: 320×180 up to 2560×1440 cells |
| **V** | Vsync on/off (off = run as fast as possible) |
| **C** / **H** / **Esc** | Clear / hide the stats / quit |

## How it works

The world is a grid of cells, each a 4-byte `struct`: material, colour shade, life (for fire) and a clock stamp. Every frame the program walks the grid and applies each material's rule. Each rule is only a few lines:

| Material | Rule |
|---|---|
| **Sand** | Fall; else slide diagonally. Heavier than water, so it sinks through it. |
| **Water** | Same as sand, but if it can't go down it **flows sideways** (up to 4 cells a frame), so lakes level out. |
| **Stone** | Never moves. |
| **Wood** | Never moves, but catches fire. |
| **Fire** | Flickers upward and burns out in under a second. Sets touching wood alight. |
| **Burning wood** | Stays put, throws off flames, spreads to nearby wood, crumbles when burnt through. Water puts it out. |

Realistic heaps, lakes and spreading fires all **emerge** from those local rules. Nothing in the code knows what a "pile" or a "lake" is.

A few details that make it work:
- **Scan from the bottom up.** A falling grain lands in a row that has already been processed, so it can't fall twice in one frame.
- **Alternate left-to-right and right-to-left every frame,** or every pile leans to one side.
- **Clock stamps:** each cell records the frame it last moved, so something moving *up* (fire) or *sideways* (water) into a row that hasn't been processed yet is skipped instead of moved again.
- **One block of memory:** the whole grid is a single `std::vector<Cell>`, read in order, which is what the CPU's cache is fastest at.

Each frame is **input → update → draw**. Drawing gives each cell one pixel in a texture, and the graphics card stretches it to fill the window.

## How fast is it?

The overlay shows frames per second and how many of the 16.7 ms in each 60 FPS frame go to simulating and drawing. Off screen, with the world half full of sand and water (built with `-O2`):

| World | Cells | Moving particles | Time per step | Max FPS |
|---|---:|---:|---:|---:|
| 320 × 180 | 57,600 | 18,241 | 0.31 ms | ~3,200 |
| 640 × 360 | 230,400 | 72,743 | 1.30 ms | ~770 |
| 1280 × 720 | 921,600 | 291,512 | 5.18 ms | ~190 |
| 2560 × 1440 | 3,686,400 | 1,164,985 | 20.72 ms | ~48 |

About **300,000 moving particles at 190 FPS**, on a single core. Only past a million particles does it drop below 60.

## The compiler race

`make race` builds the **same source code** five ways and times one step of the 1280 × 720 world (291,512 particles):

| Compiler setting | Time per step | Max FPS | vs `-O0` |
|---|---:|---:|---:|
| `-O0`: no optimisation | 30.22 ms | 33 | 1× |
| `-O1`: basic | 6.83 ms | 146 | 4.4× |
| `-O2`: standard (the game's build) | 5.22 ms | 191 | **5.8×** |
| `-O3`: aggressive | 4.81 ms | 208 | 6.3× |
| `-O3 -march=native`: tuned for this CPU | 5.13 ms | 195 | 5.9× |

What it shows:
- **The compiler is half of C++'s speed.** Without optimisation every variable goes to memory and back, and every tiny function like `at(x, y)` is a real call. With it, values stay in CPU registers and small functions are pasted straight into the loop (*inlining*).
- **Most of the win comes from the first step.** Past `-O2` the gains are small, which is why `-O2` is the usual default.
- **CPU-specific tuning didn't help.** `-march=native` mostly unlocks SIMD instructions that do many calculations at once. Sandstorm's code is mostly decisions ("is this cell empty?") and scattered memory reads, not bulk math. **Optimisation depends on the shape of the code.**
- **Benchmarks wobble.** Repeat runs differ by a few percent (another run measured `-O0` at 29.07 ms and `-O3` at 4.54 ms), so small gaps like `-O3` vs `-O3 -march=native` are within the noise. The 5–6× gap from `-O0` to `-O2` is not.

To feel it, `make slow` builds and runs an unoptimised copy of the game (its overlay says `build: -O0`). Try the 1280 × 720 world with stress rain in both.

## Build & run

Needs a C++20 compiler and [SDL3](https://www.libsdl.org/), the cross-platform media library used by many Steam games and emulators. On Ubuntu:

```sh
sudo apt install g++ libsdl3-dev pkg-config
make run              # build and play
./sandstorm --demo    # start with the demo scene
make slow             # the unoptimised build
make race             # the compiler race (test programs go in build/)
```

## Code

```
src/world.hpp, world.cpp   the grid, the materials and their rules (no graphics code)
src/main.cpp               window, input, drawing, stats overlay, demo scene
bench/race.cpp             times the simulation with no window, for the compiler race
```

The simulation knows nothing about windows or SDL. That keeps it easy to test in a text grid and to time on its own.

C++ features used: classes with private data, `enum class`, `std::vector`, `std::unique_ptr` (a new world per size, freed automatically), lambdas, `constexpr`, `<random>` and `<chrono>`.

## Ideas for later versions

This is Version 1 (V1). Some ideas for V2 and beyond:

- **Multithreading:** split the world into strips and simulate them on several cores at once
- More materials: oil (floats on water, burns), lava (sets things alight, turns water to stone), plants (grow in wet sand)
- Save and load scenes
- `make race` that repeats each run and reports the median and spread
