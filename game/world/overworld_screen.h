#ifndef PET_OVERWORLD_SCREEN_H
#define PET_OVERWORLD_SCREEN_H

#include "../../engine/core/screen.h"
#include "../world/tileset.h"

class OverworldScreen : public Screen {
public:
    void handle_input(const Input& input, Game& game) override;
    void update(Game& game) override;
    void render(Renderer& renderer, Game& game) override;

private:
    TilePixels get_current_sprite();
    
    bool is_moving_ = false;
    float anim_progress_ = 0.0f;
    Direction move_dir_ = Direction::Down;
    int anim_frame_ = 0;
};

#endif // PET_OVERWORLD_SCREEN_H
