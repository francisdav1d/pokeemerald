#ifndef PET_SCREEN_H
#define PET_SCREEN_H

#include "input.h"

// Forward declaration
class Renderer;
class Game;

// ===== Screen Interface =====
// Every game state (title, overworld, battle, menu, dialogue) implements this.
class Screen {
public:
    virtual ~Screen() = default;

    // Called when this screen becomes active (pushed or revealed)
    virtual void on_enter() {}

    // Called when this screen is removed
    virtual void on_exit() {}

    // Handle input — return true if input was consumed
    virtual void handle_input(const Input& input, Game& game) = 0;

    // Update logic (called at fixed timestep)
    virtual void update(Game& game) = 0;

    // Render to the buffer
    virtual void render(Renderer& renderer, Game& game) = 0;

    // Should the screen below this one also render? (for overlays)
    virtual bool is_transparent() const { return false; }
};

#endif // PET_SCREEN_H
