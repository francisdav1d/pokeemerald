#ifndef PET_GAME_H
#define PET_GAME_H

#include "types.h"
#include "input.h"
#include "screen.h"
#include "../render/renderer.h"
#include <stack>
#include <memory>
#include <vector>

// Forward declarations for game data
struct Pokemon;
struct Item;

// ===== Player State =====
struct PlayerState {
    std::string name = "RED";
    int money = 3000;
    std::vector<std::shared_ptr<Pokemon>> party;
    // Bag: item_id -> count
    std::map<int, int> bag;
    // Current map and position
    int map_id = 0;
    int x = 10;
    int y = 30;
    Direction facing = Direction::Down;
    // Badges
    int badges = 0;
    // World/event flags
    std::map<std::string, bool> flags;
};

// ===== The Game class =====
// Owns the screen stack, renderer, input, player state, and the main loop.
class Game {
public:
    Game();
    ~Game();

    // Run the game (blocking main loop)
    void run();

    // Screen management
    void push_screen(std::shared_ptr<Screen> screen);
    void pop_screen();
    void replace_screen(std::shared_ptr<Screen> screen);

    // Signal to stop the game
    void quit();

    // Public accessors
    Renderer& renderer() { return renderer_; }
    const Renderer& renderer() const { return renderer_; }
    Input& input() { return input_; }
    const Input& input() const { return input_; }
    PlayerState& player() { return player_; }
    const PlayerState& player() const { return player_; }

    // RNG
    std::mt19937& rng() { return rng_; }
    const std::mt19937& rng() const { return rng_; }

    bool is_running() const { return running_; }

private:
    Renderer renderer_;
    Input input_;
    PlayerState player_;
    std::mt19937 rng_;

    std::vector<std::shared_ptr<Screen>> screen_stack_;
    bool running_ = true;

    // Pending screen operations (applied between frames)
    enum class ScreenOp { Push, Pop, Replace };
    struct PendingOp {
        ScreenOp op;
        std::shared_ptr<Screen> screen;
    };
    std::vector<PendingOp> pending_ops_;

    void apply_pending_ops();
};

#endif // PET_GAME_H
