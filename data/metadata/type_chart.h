#ifndef PET_TYPE_CHART_H
#define PET_TYPE_CHART_H

#include "../../engine/core/types.h"

// Type effectiveness multiplier
// Returns 2.0 for super effective, 0.5 for not very effective, 0.0 for immune, 1.0 for neutral
inline float get_type_effectiveness(PokemonType atk, PokemonType def) {
    // Simplified type chart for key matchups
    // Fire > Grass, Bug, Ice, Steel
    // Water > Fire, Ground, Rock
    // Grass > Water, Ground, Rock
    // Electric > Water, Flying
    // Ground > Fire, Electric, Rock, Steel, Poison
    // Flying > Grass, Fighting, Bug
    // Fighting > Normal, Rock, Ice, Dark, Steel
    // Poison > Grass, Fairy
    // Rock > Fire, Ice, Flying, Bug
    // Ice > Grass, Ground, Flying, Dragon
    // Psychic > Fighting, Poison
    // Bug > Grass, Psychic, Dark
    // Ghost > Ghost, Psychic
    // Dragon > Dragon
    // Dark > Ghost, Psychic
    // Steel > Ice, Rock, Fairy
    // Fairy > Fighting, Dragon, Dark
    // Normal > (nothing super effective)

    if (atk == PokemonType::None || def == PokemonType::None) return 1.0f;

    // Immunities
    if (atk == PokemonType::Normal  && def == PokemonType::Ghost)    return 0.0f;
    if (atk == PokemonType::Fighting && def == PokemonType::Ghost)   return 0.0f;
    if (atk == PokemonType::Ghost   && def == PokemonType::Normal)   return 0.0f;
    if (atk == PokemonType::Ground  && def == PokemonType::Flying)   return 0.0f;
    if (atk == PokemonType::Electric && def == PokemonType::Ground)  return 0.0f;
    if (atk == PokemonType::Poison  && def == PokemonType::Steel)    return 0.0f;
    if (atk == PokemonType::Dragon  && def == PokemonType::Fairy)    return 0.0f;
    if (atk == PokemonType::Psychic && def == PokemonType::Dark)     return 0.0f;

    // Super effective (2x)
    if (atk == PokemonType::Fire && (def == PokemonType::Grass || def == PokemonType::Bug || def == PokemonType::Ice || def == PokemonType::Steel)) return 2.0f;
    if (atk == PokemonType::Water && (def == PokemonType::Fire || def == PokemonType::Ground || def == PokemonType::Rock)) return 2.0f;
    if (atk == PokemonType::Grass && (def == PokemonType::Water || def == PokemonType::Ground || def == PokemonType::Rock)) return 2.0f;
    if (atk == PokemonType::Electric && (def == PokemonType::Water || def == PokemonType::Flying)) return 2.0f;
    if (atk == PokemonType::Ground && (def == PokemonType::Fire || def == PokemonType::Electric || def == PokemonType::Rock || def == PokemonType::Steel || def == PokemonType::Poison)) return 2.0f;
    if (atk == PokemonType::Flying && (def == PokemonType::Grass || def == PokemonType::Fighting || def == PokemonType::Bug)) return 2.0f;
    if (atk == PokemonType::Fighting && (def == PokemonType::Normal || def == PokemonType::Rock || def == PokemonType::Ice || def == PokemonType::Dark || def == PokemonType::Steel)) return 2.0f;
    if (atk == PokemonType::Poison && (def == PokemonType::Grass || def == PokemonType::Fairy)) return 2.0f;
    if (atk == PokemonType::Rock && (def == PokemonType::Fire || def == PokemonType::Ice || def == PokemonType::Flying || def == PokemonType::Bug)) return 2.0f;
    if (atk == PokemonType::Ice && (def == PokemonType::Grass || def == PokemonType::Ground || def == PokemonType::Flying || def == PokemonType::Dragon)) return 2.0f;
    if (atk == PokemonType::Psychic && (def == PokemonType::Fighting || def == PokemonType::Poison)) return 2.0f;
    if (atk == PokemonType::Bug && (def == PokemonType::Grass || def == PokemonType::Psychic || def == PokemonType::Dark)) return 2.0f;
    if (atk == PokemonType::Ghost && (def == PokemonType::Ghost || def == PokemonType::Psychic)) return 2.0f;
    if (atk == PokemonType::Dragon && def == PokemonType::Dragon) return 2.0f;
    if (atk == PokemonType::Dark && (def == PokemonType::Ghost || def == PokemonType::Psychic)) return 2.0f;
    if (atk == PokemonType::Steel && (def == PokemonType::Ice || def == PokemonType::Rock || def == PokemonType::Fairy)) return 2.0f;
    if (atk == PokemonType::Fairy && (def == PokemonType::Fighting || def == PokemonType::Dragon || def == PokemonType::Dark)) return 2.0f;

    // Not very effective (0.5x) — key resistances
    if (atk == PokemonType::Fire && (def == PokemonType::Fire || def == PokemonType::Water || def == PokemonType::Rock || def == PokemonType::Dragon)) return 0.5f;
    if (atk == PokemonType::Water && (def == PokemonType::Water || def == PokemonType::Grass || def == PokemonType::Dragon)) return 0.5f;
    if (atk == PokemonType::Grass && (def == PokemonType::Fire || def == PokemonType::Grass || def == PokemonType::Poison || def == PokemonType::Flying || def == PokemonType::Bug || def == PokemonType::Dragon || def == PokemonType::Steel)) return 0.5f;
    if (atk == PokemonType::Electric && (def == PokemonType::Electric || def == PokemonType::Grass || def == PokemonType::Dragon)) return 0.5f;
    if (atk == PokemonType::Fighting && (def == PokemonType::Poison || def == PokemonType::Flying || def == PokemonType::Psychic || def == PokemonType::Bug || def == PokemonType::Fairy)) return 0.5f;

    return 1.0f; // Neutral
}

#endif // PET_TYPE_CHART_H
