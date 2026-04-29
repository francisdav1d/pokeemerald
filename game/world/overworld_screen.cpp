#include "overworld_screen.h"
#include "../../engine/core/game.h"
#include "../../engine/render/renderer.h"
#include "sprites.h"
#include <algorithm>
#include <fstream>
#include <vector>
#include <map>

struct MapData {
    int w = 0, h = 0;
    int tw = 0, th = 0; // tile dimensions
    std::vector<uint8_t> pixels;
    std::vector<uint8_t> collision;
    bool loaded = false;

    bool load(const std::string& name) {
        std::string bin_path = "data/map/" + name + "/map.bin";
        std::ifstream f(bin_path, std::ios::binary);
        if (!f.is_open()) return false;
        uint16_t pw, ph;
        f.read((char*)&pw, 2);
        f.read((char*)&ph, 2);
        w = pw; h = ph;
        pixels.resize(w * h * 3);
        f.read((char*)pixels.data(), pixels.size());
        f.close();

        tw = w / 32;
        th = h / 32;

        std::string col_path = "data/map/" + name + "/collision.bin";
        std::ifstream fc(col_path, std::ios::binary);
        if (fc.is_open()) {
            collision.resize(tw * th);
            fc.read((char*)collision.data(), collision.size());
        }

        loaded = true;
        return true;
    }

    uint8_t get_behavior(int tx, int ty) {
        if (!loaded || tx < 0 || tx >= tw || ty < 0 || ty >= th) return 0xFF;
        return collision[ty * tw + tx];
    }
};

static std::map<std::string, MapData> s_map_cache;

static MapData& get_map(const std::string& name) {
    if (!s_map_cache[name].loaded) s_map_cache[name].load(name);
    return s_map_cache[name];
}

static ColorRGB get_world_pixel(int x, int y) {
    if (y < 640) {
        MapData& m = get_map("Route101");
        if (!m.loaded || x < 0 || x >= m.w || y < 0 || y >= m.h) return {0, 0, 0};
        int i = (y * m.w + x) * 3;
        return {m.pixels[i], m.pixels[i+1], m.pixels[i+2]};
    } else {
        MapData& m = get_map("LittlerootTown");
        int ly = y - 640;
        if (!m.loaded || x < 0 || x >= m.w || ly < 0 || ly >= m.h) return {0, 0, 0};
        int i = (ly * m.w + x) * 3;
        return {m.pixels[i], m.pixels[i+1], m.pixels[i+2]};
    }
}

TilePixels OverworldScreen::get_current_sprite() {
    int frame = (anim_progress_ > 0.5f) ? 2 : 1;
    if (!is_moving_) frame = 0;
    switch (move_dir_) {
        case Direction::Up:    return (frame==1)?get_sprite_brendan_up_1():(frame==2?get_sprite_brendan_up_2():get_sprite_brendan_up_0());
        case Direction::Down:  return (frame==1)?get_sprite_brendan_down_1():(frame==2?get_sprite_brendan_down_2():get_sprite_brendan_down_0());
        case Direction::Left:  return (frame==1)?get_sprite_brendan_left_1():(frame==2?get_sprite_brendan_left_2():get_sprite_brendan_left_0());
        case Direction::Right: return (frame==1)?get_sprite_brendan_right_1():(frame==2?get_sprite_brendan_right_2():get_sprite_brendan_right_0());
    }
    return get_sprite_brendan_down_0();
}

static bool can_move_to(int tx, int ty) {
    if (ty < 20) {
        MapData& m = get_map("Route101");
        uint8_t b = m.get_behavior(tx, ty);
        // Simple heuristic: behavior 0 is walk, 1-15 usually walk/grass. 
        // 4096 was behavior in JSON but behavior byte (0xFF mask) is often 0 for normal, 0x1 for tall grass.
        // If it's 0 or specifically tall grass/puddle, let them walk.
        return b == 0 || b == 0x01 || b == 0x02; 
    } else {
        MapData& m = get_map("LittlerootTown");
        uint8_t b = m.get_behavior(tx, ty - 20);
        return b == 0 || b == 0x01 || b == 0x02;
    }
}

void OverworldScreen::handle_input(const Input& input, Game& game) {
    if (is_moving_) return;

    int dx = 0, dy = 0;
    bool key_pressed = false;

    if (input.held(Action::Up)) { 
        move_dir_ = Direction::Up; dy = -1; key_pressed = true; 
    } else if (input.held(Action::Down)) { 
        move_dir_ = Direction::Down; dy = 1; key_pressed = true; 
    } else if (input.held(Action::Left)) { 
        move_dir_ = Direction::Left; dx = -1; key_pressed = true; 
    } else if (input.held(Action::Right)) { 
        move_dir_ = Direction::Right; dx = 1; key_pressed = true; 
    }

    if (key_pressed) {
        if (can_move_to(game.player().x + dx, game.player().y + dy)) {
            is_moving_ = true;
        }
    }
}

void OverworldScreen::update(Game& game) {
    if (!is_moving_) return;
    anim_progress_ += 0.1f;
    if (anim_progress_ >= 1.0f) {
        int dx = 0, dy = 0;
        if (move_dir_ == Direction::Up)    dy = -1;
        if (move_dir_ == Direction::Down)  dy =  1;
        if (move_dir_ == Direction::Left)  dx = -1;
        if (move_dir_ == Direction::Right) dx =  1;
        game.player().x = std::clamp(game.player().x + dx, 0, 19);
        game.player().y = std::clamp(game.player().y + dy, 0, 39);
        is_moving_ = false;
        anim_progress_ = 0.0f;
    }
}

void OverworldScreen::render(Renderer& renderer, Game& game) {
    float px = game.player().x * 32.0f;
    float py = game.player().y * 32.0f;

    if (is_moving_) {
        float offset = anim_progress_ * 32.0f;
        if (move_dir_ == Direction::Up)    py -= offset;
        if (move_dir_ == Direction::Down)  py += offset;
        if (move_dir_ == Direction::Left)  px -= offset;
        if (move_dir_ == Direction::Right) px += offset;
    }

    int cam_x = (int)px - (Renderer::PIXEL_W / 2) + 16;
    int cam_y = (int)py - (Renderer::PIXEL_H / 2) + 16;
    
    cam_x = std::clamp(cam_x, 0, 640 - Renderer::PIXEL_W);
    cam_y = std::clamp(cam_y, 0, 1280 - Renderer::PIXEL_H);

    for (int y = 0; y < Renderer::PIXEL_H; y++) {
        for (int x = 0; x < Renderer::PIXEL_W; x++) {
            renderer.set_pixel(x, y, get_world_pixel(cam_x + x, cam_y + y));
        }
    }

    renderer.draw_tile_pixels((int)px - cam_x, (int)py - cam_y, get_current_sprite());

    const char* loc = (game.player().y < 20) ? "ROUTE 101" : "LITTLEROOT TOWN";
    renderer.draw_text(2, 1, loc, Color::BrightYellow, Color::Black);
}
