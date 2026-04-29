#include "battle_screen.h"
#include "../data/type_chart.h"
#include "../../engine/core/game.h"

namespace {

Color hp_color(float ratio) {
    if (ratio > 0.5f) {
        return Color::BrightGreen;
    }
    if (ratio > 0.2f) {
        return Color::BrightYellow;
    }
    return Color::BrightRed;
}

} // namespace

BattleScreen::BattleScreen(std::shared_ptr<Pokemon> enemy,
                           std::string intro_text,
                           std::function<void(Game&, bool)> on_finish)
    : enemy_(std::move(enemy))
    , intro_text_(std::move(intro_text))
    , on_finish_(std::move(on_finish)) {
}

Pokemon* BattleScreen::active_player(Game& game) const {
    if (game.player().party.empty()) {
        return nullptr;
    }
    return game.player().party.front().get();
}

void BattleScreen::queue_message(const std::string& text) {
    message_ = text;
    state_ = State::Message;
}

int BattleScreen::calculate_damage(const Pokemon& attacker, const Pokemon& defender, const MoveData& move) const {
    const int base_power = std::max(1, move.power == 0 ? 10 : move.power);
    const int raw = std::max(1, ((attacker.attack() + base_power) - (defender.defense() / 2)) / 2);
    const float type_bonus = get_type_effectiveness(move.type, defender.species().type1) *
        get_type_effectiveness(move.type, defender.species().type2);
    return std::max(1, static_cast<int>(raw * type_bonus));
}

void BattleScreen::resolve_turn(Game& game) {
    Pokemon* player_mon = active_player(game);
    if (player_mon == nullptr || enemy_ == nullptr) {
        player_won_ = false;
        state_ = State::Finished;
        message_ = "Battle data missing.";
        return;
    }

    const MoveData& player_move = get_move(player_mon->move_ids[selected_move_ % player_mon->move_ids.size()]);
    enemy_->current_hp -= calculate_damage(*player_mon, *enemy_, player_move);
    if (enemy_->current_hp <= 0) {
        enemy_->current_hp = 0;
        player_won_ = true;
        game.player().money += 120;
        state_ = State::Finished;
        message_ = player_mon->nickname + " used " + player_move.name + ". You won!";
        return;
    }

    const MoveData& enemy_move = get_move(enemy_->move_ids[0]);
    player_mon->current_hp -= calculate_damage(*enemy_, *player_mon, enemy_move);
    if (player_mon->current_hp <= 0) {
        player_mon->current_hp = 0;
        player_won_ = false;
        state_ = State::Finished;
        message_ = enemy_->nickname + " used " + enemy_move.name + ". You blacked out!";
        return;
    }

    queue_message(player_mon->nickname + " used " + player_move.name + ". " +
                  enemy_->nickname + " answered with " + enemy_move.name + ".");
}

void BattleScreen::handle_input(const Input& input, Game& game) {
    if (input.pressed(Action::Quit)) {
        game.quit();
        return;
    }

    if (state_ == State::Intro) {
        if (input.pressed(Action::Confirm) || input.pressed(Action::Start)) {
            state_ = State::ChooseMove;
        }
        return;
    }

    if (state_ == State::ChooseMove) {
        Pokemon* player_mon = active_player(game);
        if (player_mon == nullptr || player_mon->move_ids.empty()) {
            player_won_ = false;
            state_ = State::Finished;
            message_ = "No moves available.";
            return;
        }

        const int move_count = static_cast<int>(player_mon->move_ids.size());
        if (input.pressed(Action::Up) || input.pressed(Action::Left)) {
            selected_move_ = (selected_move_ + move_count - 1) % move_count;
        }
        if (input.pressed(Action::Down) || input.pressed(Action::Right)) {
            selected_move_ = (selected_move_ + 1) % move_count;
        }
        if (input.pressed(Action::Cancel)) {
            player_won_ = false;
            state_ = State::Finished;
            message_ = "You fled the battle.";
        }
        if (input.pressed(Action::Confirm)) {
            resolve_turn(game);
        }
        return;
    }

    if (input.pressed(Action::Confirm) || input.pressed(Action::Start)) {
        if (state_ == State::Message) {
            state_ = State::ChooseMove;
            return;
        }
        if (state_ == State::Finished) {
            if (on_finish_) {
                on_finish_(game, player_won_);
            }
            game.pop_screen();
        }
    }
}

void BattleScreen::update(Game& game) {
    (void)game;
}

void BattleScreen::render(Renderer& renderer, Game& game) {
    Pokemon* player_mon = active_player(game);
    renderer.clear(Color::White, Color::Black);

    const int screen_w = renderer.width();
    const int screen_h = renderer.height();
    const int dialog_h = 6;
    const int top_h = std::max(10, screen_h - dialog_h - 2);
    const int enemy_x = 3;
    const int enemy_y = 3;
    const int enemy_w = std::max(24, screen_w / 3);
    const int enemy_h = 6;
    const int player_w = std::max(24, screen_w / 3);
    const int player_h = 6;
    const int player_x = screen_w - player_w - 4;
    const int player_y = std::max(8, top_h - player_h + 1);
    const int dialog_y = screen_h - dialog_h;

    renderer.fill_rect(0, 0, screen_w, screen_h, ' ', Color::White, Color::Black);
    renderer.fill_rect(0, 0, screen_w, top_h, ' ', Color::Black, Color::Green);
    renderer.fill_rect(0, top_h / 2, screen_w, top_h / 2, ' ', Color::Black, Color::BrightBlack);
    renderer.draw_box(1, 1, screen_w - 2, screen_h - 2, Color::BrightWhite, Color::Black);
    renderer.draw_box(enemy_x, enemy_y, enemy_w, enemy_h, Color::BrightCyan, Color::Black);
    renderer.draw_box(player_x, player_y, player_w, player_h, Color::BrightGreen, Color::Black);
    renderer.draw_box(2, dialog_y, screen_w - 4, dialog_h - 1, Color::White, Color::Black);

    renderer.fill_rect(screen_w - 16, 4, 10, 4, ' ', Color::Black, Color::BrightBlue);
    renderer.fill_rect(6, std::max(8, top_h - 6), 10, 4, ' ', Color::Black, Color::BrightRed);

    if (enemy_ != nullptr) {
        renderer.draw_text(enemy_x + 2, enemy_y + 1, enemy_->nickname, Color::BrightWhite, Color::Black);
        renderer.draw_text(enemy_x + 2, enemy_y + 2, "Lv " + std::to_string(enemy_->level), Color::White, Color::Black);
        const float ratio = static_cast<float>(enemy_->current_hp) / std::max(1, enemy_->max_hp());
        renderer.draw_text(enemy_x + 2, enemy_y + 3, "HP", Color::White, Color::Black);
        renderer.draw_bar(enemy_x + 5, enemy_y + 3, std::max(10, enemy_w - 8), ratio, hp_color(ratio), Color::BrightBlack, Color::Black);
    }

    if (player_mon != nullptr) {
        renderer.draw_text(player_x + 2, player_y + 1, player_mon->nickname, Color::BrightWhite, Color::Black);
        renderer.draw_text(player_x + 2, player_y + 2, "Lv " + std::to_string(player_mon->level), Color::White, Color::Black);
        renderer.draw_text(player_x + 2, player_y + 3, "HP", Color::White, Color::Black);
        const float ratio = static_cast<float>(player_mon->current_hp) / std::max(1, player_mon->max_hp());
        renderer.draw_bar(player_x + 5, player_y + 3, std::max(10, player_w - 8), ratio, hp_color(ratio), Color::BrightBlack, Color::Black);
        renderer.draw_text(player_x + 2, player_y + 4,
            std::to_string(std::max(0, player_mon->current_hp)) + "/" + std::to_string(player_mon->max_hp()),
            Color::White, Color::Black);
    }

    if (state_ == State::Intro) {
        renderer.draw_text(4, dialog_y + 1, intro_text_, Color::BrightYellow, Color::Black);
        renderer.draw_text(4, dialog_y + 3, "Press Z or Enter to battle.", Color::White, Color::Black);
        return;
    }

    if (state_ == State::ChooseMove && player_mon != nullptr) {
        renderer.draw_text(4, dialog_y + 1, "Choose a move", Color::BrightYellow, Color::Black);
        for (size_t i = 0; i < player_mon->move_ids.size(); ++i) {
            const MoveData& move = get_move(player_mon->move_ids[i]);
            const std::string prefix = (static_cast<int>(i) == selected_move_) ? "> " : "  ";
            renderer.draw_text(4, dialog_y + 2 + static_cast<int>(i), prefix + move.name, Color::White, Color::Black);
        }
        return;
    }

    renderer.draw_text(4, dialog_y + 1, message_, Color::BrightYellow, Color::Black);
    renderer.draw_text(4, dialog_y + 3, "Press Z or Enter to continue.", Color::White, Color::Black);
}
