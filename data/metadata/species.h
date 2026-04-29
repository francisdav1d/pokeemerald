#ifndef PET_SPECIES_DATA_H
#define PET_SPECIES_DATA_H

#include "../../engine/core/types.h"
#include <string>
#include <vector>

struct SpeciesData {
    int id;
    std::string name;
    PokemonType type1;
    PokemonType type2;
    int base_hp;
    int base_attack;
    int base_defense;
    int base_speed;
    std::vector<int> starting_moves;
};

inline const std::vector<SpeciesData>& get_species_database() {
    static const std::vector<SpeciesData> species = {
        {0, "Treecko",  PokemonType::Grass,  PokemonType::None, 40, 45, 35, 70, {1, 2, 7}},
        {1, "Torchic",  PokemonType::Fire,   PokemonType::None, 45, 60, 40, 45, {1, 2, 5}},
        {2, "Mudkip",   PokemonType::Water,  PokemonType::None, 50, 50, 50, 40, {4, 3, 6}},
        {3, "Poochyena",PokemonType::Dark,   PokemonType::None, 35, 55, 35, 35, {15, 16, 2}},
        {4, "Zigzagoon",PokemonType::Normal, PokemonType::None, 38, 30, 41, 60, {4, 2, 15}},
        {5, "Wingull",  PokemonType::Water,  PokemonType::Flying, 40, 30, 30, 85, {4, 19, 2}},
        {6, "Ralts",    PokemonType::Psychic,PokemonType::Fairy, 28, 25, 25, 40, {2, 14}},
    };
    return species;
}

inline const SpeciesData& get_species(int id) {
    return get_species_database().at(id);
}

#endif // PET_SPECIES_DATA_H
