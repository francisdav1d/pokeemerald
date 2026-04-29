#ifndef PET_TITLE_SCREEN_H
#define PET_TITLE_SCREEN_H

#include "../../engine/core/screen.h"

class TitleScreen : public Screen {
public:
    void handle_input(const Input& input, Game& game) override;
    void update(Game& game) override;
    void render(Renderer& renderer, Game& game) override;

private:
    int frame_count_ = 0;
};

#endif // PET_TITLE_SCREEN_H
