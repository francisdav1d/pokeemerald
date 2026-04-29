#include "renderer.h"
#include "../platform/console.h"
#include <cstdio>
#include <map>
#include <unordered_map>
#include <cstring>

Renderer::Renderer(int w, int h) : w_(w), h_(h) {
    front_.resize(w * h, {" ", Color::White, Color::Black});
    back_.resize(w * h, {" ", Color::White, Color::Black});
    pixels_.resize(PIXEL_W * PIXEL_H, {0, 0, 0});
    last_pixels_.resize(PIXEL_W * PIXEL_H, {0, 0, 0});
}

void Renderer::resize(int w, int h) {
    w_ = w;
    h_ = h;
    front_.assign(w * h, {" ", Color::White, Color::Black});
    back_.assign(w * h, {" ", Color::White, Color::Black});
}

void Renderer::clear(Color fg, Color bg) {
    std::fill(front_.begin(), front_.end(), Cell{" ", fg, bg});
}

void Renderer::clear_pixels(ColorRGB c) {
    std::fill(pixels_.begin(), pixels_.end(), c);
}

void Renderer::set_pixel(int x, int y, ColorRGB c) {
    if (pixel_in_bounds(x, y)) {
        pixels_[y * PIXEL_W + x] = c;
    }
}

void Renderer::draw_tile_pixels(int x, int y, const TilePixels& tile) {
    for (int ty = 0; ty < TILE_SIZE; ty++) {
        for (int tx = 0; tx < TILE_SIZE; tx++) {
            ColorRGB c = tile.data[ty * TILE_SIZE + tx];
            if (c.r == 255 && c.g == 0 && c.b == 255) continue; // Magenta transparency
            set_pixel(x + tx, y + ty, c);
        }
    }
}

std::string Renderer::encode_sixel() const {
    const int W = target_px_w_ - 2;
    const int H = target_px_h_ - 2;

    // Reduce colors to 3-bits per channel (512 max) for speed and smaller output
    std::vector<uint8_t> idx_buf(W * H);
    std::unordered_map<uint32_t, uint8_t> pal_map;
    std::vector<uint32_t> pal_colors;
    int num_colors = 0;

    for (int y = 0; y < H; y++) {
        int src_y = (y * PIXEL_H) / H;
        for (int x = 0; x < W; x++) {
            int src_x = (x * PIXEL_W) / W;
            ColorRGB c = pixels_[src_y * PIXEL_W + src_x];
            uint32_t q = ((c.r >> 5) << 10) | ((c.g >> 5) << 5) | (c.b >> 5);
            
            auto it = pal_map.find(q);
            uint8_t slot;
            if (it != pal_map.end()) {
                slot = it->second;
            } else if (num_colors < 255) {
                slot = (uint8_t)num_colors;
                pal_map[q] = slot;
                pal_colors.push_back(((uint32_t)(c.r & 0xE0) << 16) | ((uint32_t)(c.g & 0xE0) << 8) | (c.b & 0xE0));
                num_colors++;
            } else {
                slot = 0;
            }
            idx_buf[y * W + x] = slot;
        }
    }

    std::string out;
    out.reserve(W * H);
    out += "\033[H\033Pq";

    for (int i = 0; i < num_colors; i++) {
        uint32_t rgb = pal_colors[i];
        out += "#" + std::to_string(i) + ";2;" + 
               std::to_string(((rgb >> 16) & 0xFF) * 100 / 255) + ";" +
               std::to_string(((rgb >> 8) & 0xFF) * 100 / 255) + ";" +
               std::to_string((rgb & 0xFF) * 100 / 255);
    }

    // Sixel bands (6 rows each) with RLE compression
    std::vector<bool> color_used(num_colors, false);
    for (int band_y = 0; band_y < H; band_y += 6) {
        int band_h = std::min(6, H - band_y);

        std::fill(color_used.begin(), color_used.end(), false);
        std::vector<uint8_t> band_active;
        for (int y = 0; y < band_h; y++) {
            for (int x = 0; x < W; x++) {
                uint8_t ci = idx_buf[(band_y + y) * W + x];
                if (!color_used[ci]) {
                    color_used[ci] = true;
                    band_active.push_back(ci);
                }
            }
        }

        for (uint8_t ci : band_active) {
            out += "#" + std::to_string(ci);
            int run_len = 0;
            char run_char = 0;

            for (int x = 0; x < W; x++) {
                int sixel_val = 0;
                for (int bit = 0; bit < band_h; bit++) {
                    if (idx_buf[(band_y + bit) * W + x] == ci) sixel_val |= (1 << bit);
                }
                char ch = (char)(63 + sixel_val);

                if (ch == run_char) {
                    run_len++;
                } else {
                    if (run_len > 0) {
                        if (run_len >= 4) out += "!" + std::to_string(run_len) + run_char;
                        else out.append(run_len, run_char);
                    }
                    run_char = ch;
                    run_len = 1;
                }
            }
            if (run_len > 0) {
                if (run_len >= 4) out += "!" + std::to_string(run_len) + run_char;
                else out.append(run_len, run_char);
            }
            out += "$";
        }
        out += "-";
    }

    out += "\033\\";
    return out;
}

void Renderer::present() {
    console::write_output(encode_sixel());

    std::string ansi;
    for (int y = 0; y < h_; y++) {
        for (int x = 0; x < w_; x++) {
            int idx = y * w_ + x;
            if (front_[idx] != back_[idx]) {
                ansi += ansi_move(x, y) + ansi_fg(front_[idx].fg) + ansi_bg(front_[idx].bg) + front_[idx].glyph;
                back_[idx] = front_[idx];
            }
        }
    }
    if (!ansi.empty()) console::write_output(ansi);
    fflush(stdout);
}

void Renderer::draw_text(int x, int y, const std::string& text, Color fg, Color bg) {
    for (size_t i = 0; i < text.length() && (x + (int)i) < w_; i++) {
        Cell& c = cell_at(x + (int)i, y);
        c.glyph = text[i];
        c.fg = fg;
        c.bg = bg;
    }
}

void Renderer::draw_text_centered(int y, const std::string& text, Color fg, Color bg) {
    int x = (w_ - (int)text.length()) / 2;
    draw_text(x, y, text, fg, bg);
}

void Renderer::draw_box(int x, int y, int w, int h, Color fg, Color bg) {
    for (int iy = 0; iy < h; iy++) {
        for (int ix = 0; ix < w; ix++) {
            Cell& c = cell_at(x + ix, y + iy);
            c.glyph = " ";
            c.fg = fg;
            c.bg = bg;
        }
    }
}

bool Renderer::pixel_in_bounds(int x, int y) const {
    return x >= 0 && x < PIXEL_W && y >= 0 && y < PIXEL_H;
}

Cell& Renderer::cell_at(int x, int y) { return front_[y * w_ + x]; }
const Cell& Renderer::cell_at(int x, int y) const { return front_[y * w_ + x]; }

std::string Renderer::ansi_move(int x, int y) { return "\033[" + std::to_string(y + 1) + ";" + std::to_string(x + 1) + "H"; }
std::string Renderer::ansi_fg(Color c) { return "\033[" + std::to_string(30 + (int)c % 8 + ((int)c >= 8 ? 60 : 0)) + "m"; }
std::string Renderer::ansi_bg(Color c) { return "\033[" + std::to_string(40 + (int)c % 8 + ((int)c >= 8 ? 60 : 0)) + "m"; }