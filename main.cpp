#include "engine/core/game.h"
#include "engine/platform/console.h"
#include "game/screens/title_screen.h"
#include <memory>
#include <windows.h>
#include <cstdio>

int main() {
    // 1. Initialize console (ANSI, Input Modes, UTF-8)
    console::initialize();

    // 2. Maximize and wait properly
    HWND hwnd = GetConsoleWindow();
    ShowWindow(hwnd, SW_MAXIMIZE);
    
    // Loop until window is actually large or 1 second passed
    int width = 0, height = 0;
    for (int i = 0; i < 20; i++) {
        width = console::get_pixel_width();
        height = console::get_pixel_height();
        if (width > 800) break; 
        Sleep(50);
    }

    // 3. Fallbacks
    if (width <= 0) width = 1280;
    if (height <= 0) height = 720;

    // 4. Enter alt buffer and hide cursor (via ANSI)
    printf("\033[?1049h\033[?25l\033[2J");
    fflush(stdout);

    try {
        Game game;
        // Calculate best-fit 1.5:1 ratio (480x320)
        int target_w = width;
        int target_h = height;
        float aspect = 480.0f / 320.0f;

        if ((float)width / height > aspect) {
            target_w = (int)(height * aspect);
        } else {
            target_h = (int)(width / aspect);
        }

        game.renderer().set_target_size(target_w, target_h);
        game.push_screen(std::make_shared<TitleScreen>());
        game.run();
    } catch (...) {
        // console::shutdown() will be called via atexit
    }

    // 5. Restore terminal state
    console::shutdown();
    
    return 0;
}