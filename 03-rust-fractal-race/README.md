# Fractal Race: the Mandelbrot set in Rust and Python

**Part 3 of [metal-to-markup](../README.md)**, a tour of today's most useful programming languages, from the hardware itself out to the web.

![A glowing spiral from deep inside the Mandelbrot set](docs/spiral.png)

## Why Rust?

C and C++ are fast, but they trust you with the computer's memory. Use a piece of memory after giving it back, or let two threads write to the same spot, and you get crashes and security holes that can hide for years.

Rust runs at the same kind of speed, but its compiler checks how your code uses memory **before the program ever runs**. Whole families of bugs simply don't build. That's why Linux, Windows and Android have started using it for new low-level code.

## The race

The same picture, computed by the same algorithm, in plain Python and in Rust:

```
$ cargo run --release -- race
Racing a 960 x 540 picture, up to 500 steps a pixel.

Python ................    5.182 s       1x
Rust, 1 thread ........    0.108 s      48x
Rust, 8 threads .......    0.018 s     281x

All three agree on every pixel: 38.8 million steps of z = z² + c each.
```

That's on a Ryzen 5 2400G (4 cores, 8 threads) with Python 3.14 and Rust 1.100. Three runs gave 46–48× on one thread and 258–305× on all of them.

What it shows:
- **Compiled beats interpreted at raw arithmetic.** Rust turns the loop into a handful of CPU instructions ahead of time. Python works out what each `*` and `+` means as it goes, every time.
- **The extra cores are nearly free.** Each pixel is independent, so the work splits cleanly. The gain is about 6× rather than 8× because there are only 4 real cores: each one runs two threads that share its hardware.
- **It's a fair course, but Python's worst one.** The program checks that both languages took exactly the same number of steps on every pixel. But real Python projects hand this kind of loop to a library like NumPy, which is written mostly in C. Python is popular for how quickly you can *write* it.

## Draw your own

```sh
cargo run --release -- draw --spot spiral
cargo run --release -- draw --spot seahorse --palette ocean --size 3840x2160 --output wallpaper.png
cargo run --release -- draw --center -0.75,0.1 --zoom 50
```

| Option | Does |
|---|---|
| `--spot` | A good place to look: `full`, `seahorse`, `elephant`, `spiral`, `mini` |
| `--center X,Y` and `--zoom N` | Find your own place |
| `--palette` | `ember`, `ocean`, `forest`, `mono` |
| `--size` | Width x height in pixels |
| `--steps` | How long to wait for a point to escape. Raise it if detail looks filled in. |
| `--samples` | 1–4. Higher is smoother and slower. |
| `--output` | File name (default `fractal.png`; replaces an existing file) |

## How it works

Pick a point *c* on a flat plane. Start with *z* = 0 and keep repeating one step:

> **z = z² + c**

For some points *z* stays small forever. Those are the Mandelbrot set, drawn in black. For the rest *z* flies off to infinity, and the colour shows **how many steps it took to escape**. That's the entire recipe: all the spirals come out of that one line.

*z* and *c* are complex numbers, which here just means each has an x part and a y part. The next section walks through the code that does it.

## Reading the code

### The Rust version

This function, from `src/fractal.rs`, takes one point and counts the steps until it escapes. Nearly all of the race is spent inside it:

```rust
fn escape(cx: f64, cy: f64, max_steps: u32) -> Point {
    let (mut x, mut y) = (0.0, 0.0);
    let mut distance = 0.0;
    for steps in 0..max_steps {
        let (xx, yy) = (x * x, y * y);
        distance = xx + yy;
        if distance > ESCAPE {
            return Point { steps, distance };
        }
        y = 2.0 * x * y + cy;
        x = xx - yy + cx;
    }
```

- **`cx: f64`** says what kind of value this is: a 64-bit decimal number. `u32` is a whole number that can't be negative. `-> Point` is what the function hands back.
- **`let` and `let mut`**: values in Rust can't change unless you ask. `x` and `y` are `mut` (mutable) because they change every step. `xx` and `yy` aren't, so changing one by accident is a compiler error.
- **No type on `x`**: the compiler works out that it's an `f64` from how it's used. You write types where functions meet, and it fills in most of the rest.
- **The last two lines are z = z² + c**, split into its x and y parts. The order matters: the new `y` needs the *old* `x`, so `y` goes first.

This one fills in a row of the picture:

```rust
fn compute_row(&self, y: usize, row: &mut [Point]) {
```

The `&` means **borrow**: use it, but don't own it. `&self` borrows the view (size, position, zoom) just to read it. `&mut [Point]` borrows one row in order to change it, and nobody else can touch that row until the function is done. That's the promise that makes it safe to give every row to a different core.

### The Python version

The same function, from `python/mandelbrot.py`:

```python
def escape(cx, cy, max_steps):
    x = y = 0.0
    for steps in range(max_steps):
        xx, yy = x * x, y * y
        if xx + yy > ESCAPE:
            return steps
        y = 2.0 * x * y + cy
        x = xx - yy + cx
    return max_steps
```

It's almost the same code, and a little easier on the eye: no types, no `mut`, no braces. (The Rust one also hands back `distance`, which is used to blend the colours smoothly.)

### Same maths, different work

| | Rust | Python |
|---|---|---|
| **Types** | Settled before the program runs | Checked at every operation, while it runs |
| **What `x * x` costs** | Little more than the multiplication | Read the instruction, check what `x` is, pick the right multiply, **multiply**, store the result as an object |
| **Changing a value** | Only if marked `mut` | Always allowed |
| **Mistakes with types** | The program won't build | Found when that line runs |
| **Time per step in the race** | about 2.8 ns | about 134 ns |

*(ns = nanoseconds, billionths of a second: the one-thread times above divided by 38.8 million steps.)*

The CPU multiplies equally fast for both. **Python isn't slower at arithmetic; it does more around each piece of arithmetic**, because `x` could be anything: a whole number, a decimal, even text. Rust asks you to settle that up front, and the compiler removes the checks.

So it's a trade. Rust takes more of *your* time while writing, and Python takes more of the *computer's* time while running. Over 38.8 million steps the computer's time matters. In a short script you run once, yours usually matters more.

## Fearless concurrency

Here's the loop over the rows of the picture, on one core and then on all of them:

```rust
points.chunks_mut(self.width)       // one core
points.par_chunks_mut(self.width)   // every core
```

That one word is the whole change, thanks to a library called [rayon](https://github.com/rayon-rs/rayon). In many languages it would be a nervous moment: what if two threads write to the same place? In Rust, the compiler has already checked.

To see it say no, `broken/two_painters.rs` has two threads painting over the same picture:

```rust
s.spawn(|| picture.fill(1));
s.spawn(|| picture.fill(2));
```

```
$ rustc --edition 2024 broken/two_painters.rs
error[E0499]: cannot borrow `picture` as mutable more than once at a time
14 |         s.spawn(|| picture.fill(1));
   |                    ------- first borrow occurs due to use of `picture` in closure
15 |         s.spawn(|| picture.fill(2));
   |                 ^^ ------- second borrow occurs due to use of `picture` in closure
```

*(Shortened: the real message says more.)*

That's Rust's central rule, called **borrowing**: many can look at a piece of data, or *one* can change it, but never both at once. A bug that might have been a once-a-month mystery crash is a message on your screen instead.

The fix is in `broken/two_painters_fixed.rs`: split the picture into two halves that can't overlap, and give each thread its own. `par_chunks_mut` does the same thing with rows.

## Build & run

You need Rust 1.89 or newer, a C compiler for linking (`sudo apt install gcc` on Ubuntu), and `python3` for the race. Get Rust from [rustup.rs](https://rustup.rs). The site suggests piping a script straight into your shell; it's safer to download the installer, check it against its published SHA-256, and then run it.

```sh
cargo run --release -- race     # the race
cargo run --release -- draw     # draw fractal.png
cargo run --release -- --help   # every option
cargo test                      # the tests
```

`cargo` is Rust's build tool and package manager in one. Don't skip `--release`: without it you get a much slower build meant for debugging.

**Libraries used:** [rayon](https://crates.io/crates/rayon) 1.12.0 (parallel loops) and [png](https://crates.io/crates/png) 0.18.1 (writing the file). `Cargo.lock` pins them, and the 15 small libraries they rely on, to exact versions with checksums.

## Code

```
src/fractal.rs         the maths, and the one-core and all-cores loops
src/palette.rs         step counts to colours
src/picture.rs         smoothing, and saving the PNG
src/race.rs            runs and times all three racers, and checks they agree
src/main.rs            command-line options
python/mandelbrot.py   the Python racer
broken/                the program Rust refuses to build, and its fix
```

Rust features used: ownership and borrowing, `Option` instead of null, `Result` and `?` for errors, iterators, closures, pattern matching, modules and built-in tests. There's no `unsafe` code in this project's own source.

## Ideas for later versions

This is Version 1 (V1). Some ideas for V2 and beyond:

- An interactive window you can zoom with the mouse
- A zoom-in video
- Compile it to WebAssembly and run it in the browser, for [Markup Arcade](../11-typescript-arcade/PROPOSAL.md)
- A NumPy racer, for a fairer look at how Python is really used
- Zoom past the limits of 64-bit numbers
