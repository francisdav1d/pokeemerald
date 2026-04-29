#ifndef PET_TYPES_H
#define PET_TYPES_H

#include <string>
#include <vector>
#include <map>
#include <stack>
#include <memory>
#include <functional>
#include <cmath>
#include <cstdint>
#include <algorithm>
#include <sstream>
#include <array>
#include <random>
#include <utility>

// ===== Screen Dimensions =====
constexpr int SCREEN_WIDTH  = 120;
constexpr int SCREEN_HEIGHT = 40;
constexpr int TILE_SIZE     = 32;

// ===== Color System =====
// Using ANSI 16-color as baseline
enum class Color : uint8_t {
    Black        = 0,
    Red          = 1,
    Green        = 2,
    Yellow       = 3,
    Blue         = 4,
    Magenta      = 5,
    Cyan         = 6,
    White        = 7,
    BrightBlack  = 8,
    BrightRed    = 9,
    BrightGreen  = 10,
    BrightYellow = 11,
    BrightBlue   = 12,
    BrightMagenta= 13,
    BrightCyan   = 14,
    BrightWhite  = 15,
    Custom       = 16 // Used for TrueColor Sixel
};

struct ColorRGB {
    uint8_t r, g, b;
};

struct RGB {
    int r, g, b;
};

inline RGB get_color_rgb(Color c) {
    switch (c) {
        case Color::Black:         return {0, 0, 0};
        case Color::Red:           return {170, 0, 0};
        case Color::Green:         return {0, 170, 0};
        case Color::Yellow:        return {170, 85, 0};
        case Color::Blue:          return {0, 0, 170};
        case Color::Magenta:       return {170, 0, 170};
        case Color::Cyan:          return {0, 170, 170};
        case Color::White:         return {170, 170, 170};
        case Color::BrightBlack:   return {85, 85, 85};
        case Color::BrightRed:     return {255, 85, 85};
        case Color::BrightGreen:   return {85, 255, 85};
        case Color::BrightYellow:  return {255, 255, 85};
        case Color::BrightBlue:    return {85, 85, 255};
        case Color::BrightMagenta: return {255, 85, 255};
        case Color::BrightCyan:    return {85, 255, 255};
        case Color::BrightWhite:   return {255, 255, 255};
        default:                   return {0, 0, 0};
    }
}

// ===== Cell: one character on screen =====
struct Cell {
    std::string glyph = " ";
    Color fg      = Color::White;
    Color bg      = Color::Black;

    bool operator==(const Cell& o) const {
        return glyph == o.glyph && fg == o.fg && bg == o.bg;
    }
    bool operator!=(const Cell& o) const { return !(*this == o); }
};

// ===== Direction =====
enum class Direction { Up, Down, Left, Right };

// ===== Tile types for the overworld =====
enum class TileType : uint8_t {
    Grass       = 0,   // walkable, may trigger encounters
    Path        = 1,   // walkable, no encounters
    Wall        = 2,   // impassable
    Water       = 3,   // impassable (no Surf yet)
    TallGrass   = 4,   // walkable, higher encounter rate
    Door        = 5,   // warp trigger
    Ledge       = 6,   // one-way jump
    Sand        = 7,   // walkable
    Tree        = 8,   // impassable (Cut later)
    Sign        = 9,   // interactable
    NPC         = 10,  // blocked by NPC
    Floor       = 11,  // indoor walkable
    Counter     = 12,  // impassable, interact over
};

// ===== Pokemon Types =====
enum class PokemonType : uint8_t {
    Normal, Fire, Water, Grass, Electric, Ice,
    Fighting, Poison, Ground, Flying, Psychic,
    Bug, Rock, Ghost, Dragon, Dark, Steel, Fairy,
    None
};

// ===== Move Category =====
enum class MoveCategory : uint8_t {
    Physical, Special, Status
};

// ===== Tile Pixels (2x scaled GBA tile) =====
struct TilePixels {
    std::array<ColorRGB, TILE_SIZE * TILE_SIZE> data;
};

#endif // PET_TYPES_H
