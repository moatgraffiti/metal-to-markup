// main.cpp: Sandstorm. Opens a window, reads the mouse, runs the world
// and draws it, as many times a second as it can (60 with vsync on).
#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "world.hpp"

constexpr int WINDOW_W = 1280, WINDOW_H = 720;

// Which compiler settings built this copy (the Makefile sets it for the slow build).
#ifndef BUILD_LABEL
#define BUILD_LABEL "-O2 (optimised)"
#endif
constexpr uint32_t BACKGROUND = 0xFF161923;   // dark navy (ARGB: alpha, red, green, blue)

// World sizes for the stress test, picked with [ and ]. The window stays the
// same size; bigger worlds just have smaller cells.
struct Size { int w, h; };
constexpr Size SIZES[] = {{320, 180}, {640, 360}, {1280, 720}, {2560, 1440}};
constexpr int NUM_SIZES = sizeof SIZES / sizeof SIZES[0];

uint32_t rgb(int r, int g, int b) { return 0xFF000000u | r << 16 | g << 8 | b; }

// Turn a cell into a colour (0xAARRGGBB).
uint32_t colour(const Cell& c) {
    int s = c.shade;
    switch (c.type) {
        case Material::Sand:  return rgb(230 - s, 190 - s, 110 - s / 2);
        case Material::Water: return rgb(40 + s / 4, 110 + s / 2, 220 - s / 2);
        case Material::Stone: return rgb(120 - s, 122 - s, 130 - s);
        case Material::Wood:  return rgb(110 - s / 2, 70 - s / 2, 40 - s / 4);
        case Material::Fire: {
            // young fire is bright yellow, dying fire is deep red
            int heat = std::min<int>(c.life, 60);
            return rgb(255, 60 + heat * 3, heat * 2 / 3);
        }
        case Material::Burning: return rgb(200 + s, 70 + s, 20);   // glowing embers
        default: return BACKGROUND;
    }
}

struct Choice { SDL_Keycode key; Material material; const char* name; };
constexpr Choice CHOICES[] = {
    {SDLK_1, Material::Sand, "sand"},  {SDLK_2, Material::Water, "water"},
    {SDLK_3, Material::Stone, "stone"}, {SDLK_4, Material::Fire, "fire"},
    {SDLK_5, Material::Wood, "wood"},
};

// The demo scene (D key, or ./sandstorm --demo): a stone bowl of water with
// sand pouring in, a dune, and a wooden tower with a fire at its base.
// Positions are fractions of the world, so it fits any world size.
void demo_scene(World& w) {
    w.clear();
    const int W = w.width(), H = w.height();
    auto X = [&](double f) { return static_cast<int>(f * W); };   // a lambda: a small inline function
    auto Y = [&](double f) { return static_cast<int>(f * H); };
    auto fill = [&](int x0, int y0, int x1, int y1, Material m) {
        for (int y = std::max(0, y0); y < std::min(H, y1); ++y)
            for (int x = std::max(0, x0); x < std::min(W, x1); ++x)
                w.at(x, y) = Cell{m, static_cast<uint8_t>((x * 7 + y * 13) % 40), 0, 0};
    };
    const int t = std::max(2, W / 160);                             // wall thickness

    fill(0, Y(0.94), W, H, Material::Stone);                         // ground
    fill(X(0.05), Y(0.55), X(0.05) + t, Y(0.94), Material::Stone);   // bowl: left wall
    fill(X(0.45), Y(0.55), X(0.45) + t, Y(0.94), Material::Stone);   //       right wall
    fill(X(0.05) + t, Y(0.70), X(0.45), Y(0.94), Material::Water);   //       water
    fill(X(0.20), Y(0.30), X(0.25), Y(0.30) + t, Material::Stone);   // a narrow ledge above the lake...
    fill(X(0.17), Y(0.18), X(0.28), Y(0.30), Material::Sand);        // ...piled with sand that spills in
    fill(X(0.50), Y(0.80), X(0.68), Y(0.94), Material::Sand);        // a dune (it slumps into a heap)
    fill(X(0.78), Y(0.35), X(0.80), Y(0.94), Material::Wood);        // tower: left post
    fill(X(0.90), Y(0.35), X(0.92), Y(0.94), Material::Wood);        //        right post
    for (double f = 0.40; f < 0.94; f += 0.12)                       //        beams
        fill(X(0.80), Y(f), X(0.90), Y(f) + t, Material::Wood);
    fill(X(0.76), Y(0.90), X(0.94), Y(0.94), Material::Fire);        // the fire at its base
    for (int y = Y(0.90); y < Y(0.94); ++y)
        for (int x = X(0.76); x < X(0.94); ++x) w.at(x, y).life = 60;
}

// 1234567 -> "1,234,567"
std::string commas(long n) {
    std::string s = std::to_string(n);
    for (int i = static_cast<int>(s.size()) - 3; i > 0; i -= 3) s.insert(i, ",");
    return s;
}

// Everything that depends on the world size, rebuilt when the size changes.
struct Canvas {
    std::unique_ptr<World> world;    // unique_ptr: owns the World, frees it automatically
    SDL_Texture* texture = nullptr;
    std::vector<uint32_t> pixels;

    void build(SDL_Renderer* r, Size size) {
        if (texture) SDL_DestroyTexture(texture);
        world = std::make_unique<World>(size.w, size.h);
        // A texture is an image on the graphics card: one pixel per cell,
        // stretched (or shrunk) to fill the window, kept blocky.
        texture = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, size.w, size.h);
        SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
        pixels.assign(static_cast<size_t>(size.w) * size.h, BACKGROUND);
    }
};

int main(int argc, char** argv) {
    const bool start_with_demo = argc > 1 && SDL_strcmp(argv[1], "--demo") == 0;
    if (!SDL_Init(SDL_INIT_VIDEO)) { SDL_Log("SDL_Init failed: %s", SDL_GetError()); return 1; }

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    if (!SDL_CreateWindowAndRenderer("Sandstorm", WINDOW_W, WINDOW_H, 0, &window, &renderer)) {
        SDL_Log("window failed: %s", SDL_GetError()); return 1;
    }
    bool vsync = true;
    SDL_SetRenderVSync(renderer, 1);   // wait for the screen's refresh: smooth, caps at 60 fps

    int size_index = 0;
    Canvas canvas;
    canvas.build(renderer, SIZES[size_index]);
    if (start_with_demo) demo_scene(*canvas.world);

    Material current = Material::Sand;
    const char* current_name = "sand";
    float last_x = -1, last_y = -1;   // mouse position last frame, to draw smooth strokes
    bool stress = false, hud = true;

    // timing: measured over each second, then shown
    const double ticks_per_ms = SDL_GetPerformanceFrequency() / 1000.0;
    int frames = 0, active = 0, shown_fps = 0;
    double sim_ms = 0, draw_ms = 0, shown_sim = 0, shown_draw = 0;
    Uint64 second_start = SDL_GetPerformanceCounter();

    bool running = true;
    while (running) {
        World& world = *canvas.world;   // the current world (replaced when the size changes)

        // ---- 1. INPUT ----
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) running = false;
            if (e.type != SDL_EVENT_KEY_DOWN) continue;
            SDL_Keycode k = e.key.key;
            if (k == SDLK_ESCAPE) running = false;
            if (k == SDLK_C) world.clear();
            if (k == SDLK_D) demo_scene(world);
            if (k == SDLK_S) stress = !stress;
            if (k == SDLK_H) hud = !hud;
            if (k == SDLK_V) { vsync = !vsync; SDL_SetRenderVSync(renderer, vsync ? 1 : 0); }
            if (k == SDLK_LEFTBRACKET || k == SDLK_RIGHTBRACKET) {
                int next = std::clamp(size_index + (k == SDLK_RIGHTBRACKET ? 1 : -1), 0, NUM_SIZES - 1);
                if (next != size_index) { size_index = next; canvas.build(renderer, SIZES[size_index]); }
            }
            for (const Choice& c : CHOICES)
                if (k == c.key) { current = c.material; current_name = c.name; }
        }
        World& w = *canvas.world;   // may be a new world after [ or ]

        float mx, my;
        SDL_MouseButtonFlags buttons = SDL_GetMouseState(&mx, &my);
        bool draw = buttons & SDL_BUTTON_LMASK, erase = buttons & SDL_BUTTON_RMASK;
        if (draw || erase) {
            // window pixels -> cells, and a brush that covers the same screen area at any size
            float to_cell = static_cast<float>(w.width()) / WINDOW_W;
            int brush = std::max(2, static_cast<int>(16 * to_cell));
            if (last_x < 0) { last_x = mx; last_y = my; }
            int steps = std::max(1, static_cast<int>(std::hypot(mx - last_x, my - last_y) / 4));
            for (int i = 0; i <= steps; ++i) {
                float t = static_cast<float>(i) / steps;
                w.paint(static_cast<int>((last_x + (mx - last_x) * t) * to_cell),
                        static_cast<int>((last_y + (my - last_y) * t) * to_cell),
                        brush, erase ? Material::Empty : current);
            }
            last_x = mx; last_y = my;
        } else {
            last_x = last_y = -1;
        }

        // ---- 2. UPDATE (timed) ----
        Uint64 t0 = SDL_GetPerformanceCounter();
        if (stress) w.rain(w.width() / 3);
        active = w.step();
        Uint64 t1 = SDL_GetPerformanceCounter();

        // ---- 3. DRAW (timed): colour every cell, upload, show ----
        for (int y = 0; y < w.height(); ++y)
            for (int x = 0; x < w.width(); ++x)
                canvas.pixels[static_cast<size_t>(y) * w.width() + x] = colour(w.at(x, y));
        SDL_UpdateTexture(canvas.texture, nullptr, canvas.pixels.data(), w.width() * sizeof(uint32_t));
        Uint64 t2 = SDL_GetPerformanceCounter();
        SDL_RenderTexture(renderer, canvas.texture, nullptr, nullptr);

        sim_ms += (t1 - t0) / ticks_per_ms;
        draw_ms += (t2 - t1) / ticks_per_ms;
        ++frames;
        double elapsed = (SDL_GetPerformanceCounter() - second_start) / ticks_per_ms;
        if (elapsed >= 500) {   // refresh the numbers twice a second
            shown_fps = static_cast<int>(frames * 1000.0 / elapsed + 0.5);
            shown_sim = sim_ms / frames; shown_draw = draw_ms / frames;
            frames = 0; sim_ms = draw_ms = 0;
            second_start = SDL_GetPerformanceCounter();
        }

        // ---- HUD: SDL's built-in 8x8 debug font, drawn at 2x ----
        if (hud) {
            char line[4][160];
            SDL_snprintf(line[0], sizeof line[0], "%d FPS   simulate %.2f ms   draw %.2f ms   (60 FPS = 16.7 ms budget)",
                         shown_fps, shown_sim, shown_draw);
            SDL_snprintf(line[1], sizeof line[1], "particles moving: %s   world: %d x %d = %s cells",
                         commas(active).c_str(), w.width(), w.height(),
                         commas(static_cast<long>(w.width()) * w.height()).c_str());
            SDL_snprintf(line[2], sizeof line[2], "painting: %s   stress rain: %s   vsync: %s   build: %s",
                         current_name, stress ? "ON" : "off", vsync ? "on" : "OFF (uncapped)", BUILD_LABEL);
            SDL_snprintf(line[3], sizeof line[3], "1-5 material  D demo  S stress  [ ] world size  V vsync  C clear  H hide");
            SDL_FRect box{8, 8, 940, 4 * 22 + 12};
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 8, 10, 20, 190);
            SDL_RenderFillRect(renderer, &box);
            SDL_SetRenderScale(renderer, 1.5f, 1.5f);
            for (int i = 0; i < 4; ++i) {
                bool warn = i == 0 && shown_fps < 55 && shown_fps > 0;
                if (warn) SDL_SetRenderDrawColor(renderer, 255, 120, 90, 255);       // red when slowing
                else if (i == 3) SDL_SetRenderDrawColor(renderer, 150, 155, 170, 255);
                else SDL_SetRenderDrawColor(renderer, 236, 230, 210, 255);
                SDL_RenderDebugText(renderer, 14 / 1.5f, (16 + i * 22) / 1.5f, line[i]);
            }
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
        }
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(canvas.texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
