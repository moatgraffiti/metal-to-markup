// world.cpp: the rules of the sandbox.
#include "world.hpp"
#include <utility>

World::World(int width, int height)
    : width_(width), height_(height), cells_(width * height) {}

void World::paint(int cx, int cy, int radius, Material m) {
    // Solid materials fill the brush completely; loose ones are sprinkled.
    bool solid = m == Material::Stone || m == Material::Wood;
    for (int dy = -radius; dy <= radius; ++dy)
        for (int dx = -radius; dx <= radius; ++dx) {
            int x = cx + dx, y = cy + dy;
            if (dx * dx + dy * dy > radius * radius || !inside(x, y)) continue;
            Cell& c = at(x, y);
            if (m == Material::Empty) { c = Cell{}; continue; }
            if (c.type != Material::Empty) continue;          // don't paint over things
            if (!solid && !chance(3)) continue;               // sprinkle loose materials
            c = Cell{m, static_cast<uint8_t>(rng_() % 40),
                     static_cast<uint8_t>(30 + rng_() % 40), clock_};
        }
}

void World::clear() {
    for (Cell& c : cells_) c = Cell{};
}

// DENSITY: what can push into what. Anything can move into empty space;
// sand is heavier than water, so it sinks through it (they swap places).
bool World::can_enter(Material mover, int x, int y) const {
    if (!inside(x, y)) return false;
    Material target = at(x, y).type;
    if (target == Material::Empty) return true;
    return mover == Material::Sand && target == Material::Water;
}

void World::move(int x1, int y1, int x2, int y2) {
    std::swap(at(x1, y1), at(x2, y2));
    at(x1, y1).clock = at(x2, y2).clock = clock_;
}

// SAND: fall straight down if you can, otherwise slide down to one side.
void World::update_sand(int x, int y) {
    const Material m = Material::Sand;
    if (can_enter(m, x, y + 1)) { move(x, y, x, y + 1); return; }
    int side = chance(2) ? -1 : 1;
    if (can_enter(m, x + side, y + 1)) { move(x, y, x + side, y + 1); return; }
    if (can_enter(m, x - side, y + 1)) { move(x, y, x - side, y + 1); return; }
}

// WATER: like sand, plus one more rule: if it can't go down, flow sideways.
// It slides up to 4 cells per frame, so lakes level out quickly.
void World::update_water(int x, int y) {
    const Material m = Material::Water;
    if (can_enter(m, x, y + 1)) { move(x, y, x, y + 1); return; }
    int side = chance(2) ? -1 : 1;
    if (can_enter(m, x + side, y + 1)) { move(x, y, x + side, y + 1); return; }
    if (can_enter(m, x - side, y + 1)) { move(x, y, x - side, y + 1); return; }
    for (int dir : {side, -side}) {
        int nx = x;
        while (nx - x != 4 * dir && can_enter(m, nx + dir, y)) nx += dir;
        if (nx != x) { move(x, y, nx, y); return; }
    }
}

// HEAT, shared by flames and burning wood: may set each touching wood cell
// alight. Returns true if water is touching (which puts the fire out).
bool World::spread_heat(int x, int y) {
    bool doused = false;
    for (int dy = -1; dy <= 1; ++dy)
        for (int dx = -1; dx <= 1; ++dx) {
            if (is(x + dx, y + dy, Material::Wood) && chance(30)) {
                Cell& w = at(x + dx, y + dy);
                w.type = Material::Burning;
                w.life = static_cast<uint8_t>(120 + rng_() % 120);   // wood burns a long time
                w.clock = clock_;
            }
            if (is(x + dx, y + dy, Material::Water)) doused = true;
        }
    return doused;
}

// FIRE (a flame): flickers upward and burns out quickly.
void World::update_fire(int x, int y) {
    Cell& c = at(x, y);
    if (spread_heat(x, y) || c.life == 0 || --c.life == 0) { c = Cell{}; return; }

    // rise: straight up, up-left, up-right, or hover this frame (that's the flicker)
    int dx = static_cast<int>(rng_() % 3) - 1;
    if (chance(3)) return;
    if (is(x + dx, y - 1, Material::Empty)) move(x, y, x + dx, y - 1);
}

// BURNING WOOD: stays where it is, heats its neighbours, throws flames into
// any open space around it, and crumbles away when it's burnt through.
void World::update_burning(int x, int y) {
    Cell& c = at(x, y);
    if (spread_heat(x, y)) { c.type = Material::Wood; return; }   // doused: back to (wet) wood
    if (--c.life == 0) { c = Cell{}; return; }
    c.shade = static_cast<uint8_t>(rng_() % 40);                   // glow flickers
    int fx = x + static_cast<int>(rng_() % 3) - 1, fy = y - 1 + static_cast<int>(rng_() % 2);
    if (chance(4) && is(fx, fy, Material::Empty)) {
        Cell& f = at(fx, fy);
        f = Cell{Material::Fire, 0, static_cast<uint8_t>(10 + rng_() % 25), clock_};
    }
}

void World::rain(int count) {
    for (int i = 0; i < count; ++i) {
        int x = static_cast<int>(rng_() % width_);
        Cell& c = at(x, 0);
        if (c.type != Material::Empty) continue;
        c = Cell{chance(2) ? Material::Sand : Material::Water,
                 static_cast<uint8_t>(rng_() % 40), 0, clock_};
    }
}

int World::step() {
    ++clock_;
    int active = 0;
    // Go from the BOTTOM row up, flipping the sideways direction each frame.
    // The clock stamp skips cells that already moved this frame (e.g. fire
    // that rose into a row we haven't reached yet).
    bool left = clock_ & 1;
    for (int y = height_ - 1; y >= 0; --y)
        for (int i = 0; i < width_; ++i) {
            int x = left ? width_ - 1 - i : i;
            Cell& c = at(x, y);
            if (c.type == Material::Empty || c.type == Material::Stone || c.type == Material::Wood) continue;
            ++active;
            if (c.clock == clock_) continue;
            switch (c.type) {
                case Material::Sand:  update_sand(x, y);  break;
                case Material::Water: update_water(x, y); break;
                case Material::Fire:  update_fire(x, y);  break;
                case Material::Burning: update_burning(x, y); break;
                default: break;
            }
        }
    return active;
}
