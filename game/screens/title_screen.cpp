#include "title_screen.h"
#include "../../engine/core/game.h"
#include "../world/overworld_screen.h"

void TitleScreen::handle_input(const Input& input, Game& game) {
    if (input.pressed(Action::Start) || input.pressed(Action::Confirm)) {
        game.replace_screen(std::make_shared<OverworldScreen>());
    }
    if (input.pressed(Action::Quit)) {
        game.quit();
    }
}

void TitleScreen::update(Game& game) {
    // Animation logic for title screen
}

void TitleScreen::render(Renderer& renderer, Game& game) {
    renderer.clear(Color::BrightCyan, Color::Black);
    renderer.clear_pixels({0, 0, 170}); // Deep Blue Sea

    // Simple decorative wave
    for (int i = 0; i < 200; i++) {
        renderer.set_pixel(20 + i, 30, {255, 255, 255});
        renderer.set_pixel(150 + i, 50, {255, 255, 255});
    }

    renderer.draw_text_centered(10, "POKEMON EMERALD", Color::BrightGreen, Color::Black);
    renderer.draw_text_centered(12, "TERMINAL EDITION", Color::White, Color::Black);
    
    static int timer = 0;
    if ((timer++ / 30) % 2 == 0) {
        renderer.draw_text_centered(34, "Press START to Begin", Color::BrightWhite, Color::Black);
        renderer.draw_text_centered(36, "Press ESC to Quit", Color::BrightRed, Color::Black);
    }

    renderer.draw_text_centered(35, "(C) 2026 ANTIGRAVITY ENGINE", Color::BrightBlack, Color::Black);
}
