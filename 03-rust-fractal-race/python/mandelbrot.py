"""The Mandelbrot set in plain Python: the other car in the race.

`cargo run --release -- race` runs this for you. To time it by itself:

    python3 python/mandelbrot.py 960 540 500

It does the same arithmetic, in the same order, as src/fractal.rs.
"""

import sys
import time

ESCAPE = 65536.0


def escape(cx, cy, max_steps):
    x = y = 0.0
    for steps in range(max_steps):
        xx, yy = x * x, y * y
        if xx + yy > ESCAPE:
            return steps
        y = 2.0 * x * y + cy
        x = xx - yy + cx
    return max_steps


def compute(width, height, max_steps, center_x, center_y, pixel_size):
    rows = []
    for row in range(height):
        cy = center_y - (row - height / 2.0) * pixel_size
        rows.append([
            escape(center_x + (col - width / 2.0) * pixel_size, cy, max_steps)
            for col in range(width)
        ])
    return rows


def main():
    # WIDTH HEIGHT MAX_STEPS [--steps CENTER_X CENTER_Y PIXEL_SIZE]
    width, height, max_steps = (int(arg) for arg in sys.argv[1:4])
    center_x, center_y, pixel_size = -0.65, 0.0, 2.5 / height
    for_the_race = sys.argv[4:5] == ["--steps"]
    if for_the_race:
        center_x, center_y, pixel_size = (float(arg) for arg in sys.argv[5:8])

    start = time.perf_counter()
    rows = compute(width, height, max_steps, center_x, center_y, pixel_size)
    seconds = time.perf_counter() - start

    if for_the_race:
        print(seconds)
        for row in rows:
            print(*row)
    else:
        print(f"Python: {width} x {height}, {max_steps} steps: {seconds:.2f} s")


if __name__ == "__main__":
    main()
