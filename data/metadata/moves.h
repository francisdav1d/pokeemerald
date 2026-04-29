#ifndef PET_MOVES_DATA_H
#define PET_MOVES_DATA_H

#include "../../engine/core/types.h"
#include <string>
#include <vector>

// ===== Move Definition =====
struct MoveData {
    int id;
    std::string name;
    PokemonType type;
    MoveCategory category;
    int power;        // 0 for status moves
    int accuracy;     // 0-100
    int pp;           // max PP
    std::string description;
};

// ===== Move Database =====
// Emerald starter-relevant moves
inline const std::vector<MoveData>& get_move_database() {
    static const std::vector<MoveData> moves = {
        // ID, Name,           Type,               Category,            Pow, Acc, PP,  Description
        { 0,  "Tackle",        PokemonType::Normal,  MoveCategory::Physical, 40,  100, 35, "A basic tackle attack."},
        { 1,  "Scratch",       PokemonType::Normal,  MoveCategory::Physical, 40,  100, 35, "Scratches with claws."},
        { 2,  "Growl",         PokemonType::Normal,  MoveCategory::Status,    0,  100, 40, "Lowers foe's Attack."},
        { 3,  "Leer",          PokemonType::Normal,  MoveCategory::Status,    0,  100, 30, "Lowers foe's Defense."},
        { 4,  "Pound",         PokemonType::Normal,  MoveCategory::Physical, 40,  100, 35, "Pounds with forelegs."},
        { 5,  "Ember",         PokemonType::Fire,    MoveCategory::Special,  40,   100, 25, "A small flame attack."},
        { 6,  "Water Gun",     PokemonType::Water,   MoveCategory::Special,  40,   100, 25, "Squirts water at foe."},
        { 7,  "Absorb",        PokemonType::Grass,   MoveCategory::Special,  20,   100, 25, "Absorbs HP from foe."},
        { 8,  "Razor Leaf",    PokemonType::Grass,   MoveCategory::Physical, 55,   95,  25, "Sharp-edged leaves."},
        { 9,  "Flamethrower",  PokemonType::Fire,    MoveCategory::Special,  90,   100, 15, "Intense fire attack."},
        {10,  "Surf",          PokemonType::Water,   MoveCategory::Special,  90,   100, 15, "A big wave crashes."},
        {11,  "Thunderbolt",   PokemonType::Electric,MoveCategory::Special,  90,   100, 15, "A strong bolt of lightning."},
        {12,  "Ice Beam",      PokemonType::Ice,     MoveCategory::Special,  90,   100, 10, "An icy beam."},
        {13,  "Earthquake",    PokemonType::Ground,  MoveCategory::Physical, 100,  100, 10, "A powerful quake."},
        {14,  "Psychic",       PokemonType::Psychic, MoveCategory::Special,  90,   100, 10, "A strong psychic attack."},
        {15,  "Quick Attack",  PokemonType::Normal,  MoveCategory::Physical, 40,   100, 30, "Always strikes first."},
        {16,  "Bite",          PokemonType::Dark,    MoveCategory::Physical, 60,   100, 25, "Bites with sharp fangs."},
        {17,  "Mud Shot",      PokemonType::Ground,  MoveCategory::Special,  55,    95, 15, "Hurls mud at foe."},
        {18,  "Wing Attack",   PokemonType::Flying,  MoveCategory::Physical, 60,   100, 35, "Strikes with wings."},
        {19,  "Gust",          PokemonType::Flying,  MoveCategory::Special,  40,   100, 35, "Whips up a gust."},
        {20,  "Rock Throw",    PokemonType::Rock,    MoveCategory::Physical, 50,    90, 15, "Throws small rocks."},
        {21,  "Poison Sting",  PokemonType::Poison,  MoveCategory::Physical, 15,   100, 35, "A poison barb attack."},
        {22,  "String Shot",   PokemonType::Bug,     MoveCategory::Status,    0,    95, 40, "Lowers foe's Speed."},
        {23,  "Bug Bite",      PokemonType::Bug,     MoveCategory::Physical, 60,   100, 20, "Bites the foe."},
        {24,  "Metal Claw",    PokemonType::Steel,   MoveCategory::Physical, 50,    95, 35, "Strikes with metal claws."},
        {25,  "Dragon Breath", PokemonType::Dragon,  MoveCategory::Special,  60,   100, 20, "A strong breath attack."},
        {26,  "Mega Drain",    PokemonType::Grass,   MoveCategory::Special,  40,   100, 15, "Drains HP from foe."},
        {27,  "Leaf Blade",    PokemonType::Grass,   MoveCategory::Physical, 90,   100, 15, "Slashes with a leaf blade."},
        {28,  "Blaze Kick",    PokemonType::Fire,    MoveCategory::Physical, 85,    90, 10, "A blazing kick."},
        {29,  "Muddy Water",   PokemonType::Water,   MoveCategory::Special,  90,    85, 10, "Attacks with muddy water."},
    };
    return moves;
}

inline const MoveData& get_move(int id) {
    return get_move_database()[id];
}

#endif // PET_MOVES_DATA_H
