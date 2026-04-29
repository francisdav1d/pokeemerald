#ifndef PET_SAVE_GAME_H
#define PET_SAVE_GAME_H

#include "../../engine/core/game.h"

namespace save_game {

bool save_exists();
void write_save(const PlayerState& player);
bool load_save(PlayerState& player);
PlayerState create_new_game();

} // namespace save_game

#endif // PET_SAVE_GAME_H
