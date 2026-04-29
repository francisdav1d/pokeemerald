#ifndef PET_BATTLE_SCREEN_H
#define PET_BATTLE_SCREEN_H

#include "../../engine/core/screen.h"
#include "../pokemon.h"

class BattleScreen : public Screen {
public:
    BattleScreen(std::shared_ptr<Pokemon> enemy,
                 std::string intro_text,
                 std::function<void(Game&, bool)> on_finish);

    void handle_input(const Input& input, Game& game) override;
    void update(Game& game) override;
    void render(Renderer& renderer, Game& game) override;

private:
    enum class State {
        Intro,
        ChooseMove,
        Message,
        Finished,
    };

    std::shared_ptr<Pokemon> enemy_;
    std::string intro_text_;
    std::function<void(Game&, bool)> on_finish_;
    State state_ = State::Intro;
    std::string message_;
    int selected_move_ = 0;
    bool player_won_ = false;

    Pokemon* active_player(Game& game) const;
    void queue_message(const std::string& text);
    void resolve_turn(Game& game);
    int calculate_damage(const Pokemon& attacker, const Pokemon& defender, const MoveData& move) const;
};

#endif // PET_BATTLE_SCREEN_H
