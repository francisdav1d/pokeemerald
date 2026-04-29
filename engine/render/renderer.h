#ifndef PET_RENDERER_H
#define PET_RENDERER_H

#include <vector>
#include <string>
#include "../core/types.h"

class Renderer {
public:
    static constexpr int PIXEL_W = 480;
    static constexpr int PIXEL_H = 320;
    static constexpr int SCREEN_W = 120;
    static constexpr int SCREEN_H = 40;

    Renderer(int w = SCREEN_W, int h = SCREEN_H);
    void set_target_size(int w, int h) { target_px_w_ = w; target_px_h_ = h; }
    void resize(int w, int h);

    void clear(Color fg = Color::White, Color bg = Color::Black);
    void clear_pixels(ColorRGB c = {0, 0, 0});
    void set_pixel(int x, int y, ColorRGB c);
    void draw_tile_pixels(int x, int y, const TilePixels& tile);

    void draw_text(int x, int y, const std::string& text, Color fg = Color::White, Color bg = Color::Black);
    void draw_text_centered(int y, const std::string& text, Color fg = Color::White, Color bg = Color::Black);
    void draw_box(int x, int y, int w, int h, Color fg = Color::White, Color bg = Color::Black);

    void present();
    int width() const { return w_; }
    int height() const { return h_; }

private:
    int w_, h_;
    int target_px_w_ = 960;
    int target_px_h_ = 640;
    std::vector<Cell> front_, back_;
    std::vector<ColorRGB> pixels_, last_pixels_;

    std::string encode_sixel() const;
    bool pixel_in_bounds(int x, int y) const;
    Cell& cell_at(int x, int y);
    const Cell& cell_at(int x, int y) const;
    static std::string ansi_move(int x, int y);
    static std::string ansi_fg(Color c);
    static std::string ansi_bg(Color c);
};

#endif