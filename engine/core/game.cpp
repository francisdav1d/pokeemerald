#include "game.h"
#include "../platform/console.h"
#include <chrono>
#include <thread>

Game::Game()
    : renderer_(SCREEN_WIDTH, SCREEN_HEIGHT)
    , rng_(std::random_device{}())
{
}

Game::~Game() {
}

void Game::run() {
    console::initialize();
    struct ConsoleGuard {
        ~ConsoleGuard() { console::shutdown(); }
    } console_guard;

    renderer_.resize(console::get_width(), console::get_height());

    using clock = std::chrono::steady_clock;
    constexpr auto frame_duration = std::chrono::milliseconds(33); // ~30 FPS

    while (running_) {
        auto frame_start = clock::now();

        input_.poll();
        if (input_.pressed(Action::Quit)) quit();

        apply_pending_ops();
        if (screen_stack_.empty()) quit();

        if (running_ && !screen_stack_.empty()) {
            screen_stack_.back()->handle_input(input_, *this);
            screen_stack_.back()->update(*this);
        }

        if (!running_) break;

        renderer_.clear();

        // Render stack from bottom-most opaque screen up to top
        int render_start = (int)screen_stack_.size() - 1;
        for (int i = render_start; i > 0; i--) {
            if (!screen_stack_[i]->is_transparent()) {
                render_start = i;
                break;
            }
        }
        for (int i = render_start; i < (int)screen_stack_.size(); i++) {
            screen_stack_[i]->render(renderer_, *this);
        }

        renderer_.present();

        auto frame_end = clock::now();
        auto elapsed = frame_end - frame_start;
        if (elapsed < frame_duration) {
            std::this_thread::sleep_for(frame_duration - elapsed);
        }
    }
}

void Game::push_screen(std::shared_ptr<Screen> screen) {
    pending_ops_.push_back({ScreenOp::Push, screen});
}

void Game::pop_screen() {
    pending_ops_.push_back({ScreenOp::Pop, nullptr});
}

void Game::replace_screen(std::shared_ptr<Screen> screen) {
    pending_ops_.push_back({ScreenOp::Replace, screen});
}

void Game::quit() {
    running_ = false;
}

void Game::apply_pending_ops() {
    for (auto& op : pending_ops_) {
        switch (op.op) {
            case ScreenOp::Push:
                if (op.screen) {
                    screen_stack_.push_back(op.screen);
                    op.screen->on_enter();
                }
                break;
            case ScreenOp::Pop:
                if (!screen_stack_.empty()) {
                    screen_stack_.back()->on_exit();
                    screen_stack_.pop_back();
                    if (!screen_stack_.empty()) screen_stack_.back()->on_enter();
                }
                break;
            case ScreenOp::Replace:
                if (!screen_stack_.empty()) {
                    screen_stack_.back()->on_exit();
                    screen_stack_.pop_back();
                }
                if (op.screen) {
                    screen_stack_.push_back(op.screen);
                    op.screen->on_enter();
                }
                break;
        }
    }
    pending_ops_.clear();
}
