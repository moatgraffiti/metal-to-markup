// world.hpp: the sandbox world, a grid of cells.
#pragma once
#include <cstdint>
#include <random>
#include <vector>

// What a cell is made of. "enum class" = a set of named values that
// can't be mixed up with plain numbers by accident.
enum class Material : uint8_t { Empty, Sand, Water, Stone, Fire, Wood, Burning };
// Burning = wood that's on fire: it stays put, throws off flames, then crumbles away.

// One cell of the grid: 4 bytes, so a 320 x 180 world is only ~230 KB.
struct Cell {
    Material type = Material::Empty;
    uint8_t  shade = 0;   // small random colour variation, so materials look natural
    uint8_t  life = 0;    // fire: frames left before it burns out
    uint8_t  clock = 0;   // which frame last moved this cell (stops double moves)
};

class World {
public:
    World(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    // Read or change the cell at column x, row y (row 0 is the top).
    const Cell& at(int x, int y) const { return cells_[y * width_ + x]; }
    Cell&       at(int x, int y)       { return cells_[y * width_ + x]; }
    bool inside(int x, int y) const { return x >= 0 && x < width_ && y >= 0 && y < height_; }
    bool is(int x, int y, Material m) const { return inside(x, y) && at(x, y).type == m; }

    // Fill (or erase) a round blob of cells, as the mouse brush does.
    void paint(int cx, int cy, int radius, Material m);
    void clear();

    // Advance the simulation by one step (one frame).
    // Returns how many particles were active (sand, water, fire, burning wood).
    int step();

    // Stress test: drop `count` random grains of sand and water along the top row.
    void rain(int count);

private:
    void update_sand(int x, int y);
    void update_water(int x, int y);
    void update_fire(int x, int y);
    void update_burning(int x, int y);
    bool spread_heat(int x, int y);   // ignite nearby wood; true if water is touching

    bool can_enter(Material mover, int x, int y) const;   // could `mover` move into (x, y)?
    void move(int x1, int y1, int x2, int y2);             // swap two cells, marking both as moved
    int  chance(int one_in) { return rng_() % one_in == 0; }

    int width_, height_;
    std::vector<Cell> cells_;   // the grid, stored row by row in one block of memory
    std::mt19937 rng_{12345};   // random numbers (Mersenne Twister)
    uint8_t clock_ = 0;         // frame counter, compared with Cell::clock
};
