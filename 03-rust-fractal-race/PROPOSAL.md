# Proposal: Fractal Race, Rust vs Python

**Status:** proposed · **Part 3 of [metal-to-markup](../README.md)**

## Why Rust?
Rust gives you C-level speed while making whole classes of bugs impossible: no null pointer crashes, no use-after-free, no data races. The compiler checks your code's memory use before it ever runs. That's why Linux, Windows, Android and Cloudflare have started adopting it for new low-level code.

## The project
Render the Mandelbrot fractal to a PNG, with the same algorithm written in Rust and in plain Python, and race them.

```
$ cargo run --release -- race
Python ............ 41.8 s
Rust (1 thread) .... 0.62 s   67x faster
Rust (all cores) ... 0.09 s   464x faster
```

- Command-line options for size, zoom, center point and colour palette
- Writes a high-resolution PNG you can use as a wallpaper

## The fun twist: fearless concurrency
Going multi-core in Rust takes changing one line (`iter()` → `par_iter()` with the rayon library). The README also includes a deliberately broken version where two threads write to the same buffer, together with the compiler error that refuses to build it. That's Rust's safety promise, caught at compile time instead of as a mystery crash.

## What it shows off
- Cargo, Rust's build tool and package manager
- Ownership and borrowing
- Safe parallelism with rayon

## Tools needed
- Rust via [rustup](https://rustup.rs) (download the installer and read it before running it, rather than piping it straight into a shell)
- python3 (installed)

## Later ideas
- Interactive zoom window
- Animated zoom-in video
- Compile to WebAssembly and run it in the browser (links to project 11)
