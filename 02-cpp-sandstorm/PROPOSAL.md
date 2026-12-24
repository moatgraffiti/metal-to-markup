# Proposal: Sandstorm, a particle sandbox in C++

**Status:** 🌱 V1 (Version 1). This was the original plan; see [README.md](README.md) for the current version. · **Part 2 of [metal-to-markup](../README.md)**

## Why C++?
C++ is C plus powerful ways to organize big programs (classes, templates, the standard library) without giving up speed. That's why game engines (Unreal), browsers (Chrome) and graphics tools are written in it. Anything that has to do a lot of math, 60 times a second, is C++ territory.

## The project
A window full of sand, water and sparks you can paint with the mouse. Every grain is a particle with simple physics: it falls, piles up, slides and splashes.

- Left-click to paint particles, right-click to erase, number keys pick the material
- Materials: sand (piles), water (flows), stone (static), fire (rises, burns out)
- Live HUD showing particle count and frames per second

## The fun twist: push it until it breaks
A "stress" key keeps adding particles while the HUD tracks FPS. See how many particles C++ can handle before it drops below 60fps. Then rebuild with optimizations off (`-O0`) and watch the number crash. It's a hands-on lesson in why performance-critical code is written in C++.

## What it shows off
- Classes and structs for particles and the world grid
- `std::vector` and cache-friendly memory layout
- Compiler optimization levels and their real effect

## Tools needed
- g++ (installed)
- [SDL3](https://www.libsdl.org/), the cross-platform media library behind many Steam games and emulators (`sudo apt install libsdl3-dev pkg-config`). raylib was the first plan, but Ubuntu doesn't package it.

## Later ideas
- Multithreaded simulation with `std::thread`
- Save/load your sandbox
- More materials: oil, lava, plants
