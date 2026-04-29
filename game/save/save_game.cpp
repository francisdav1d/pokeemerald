#include "save_game.h"
#include "../data/items.h"
#include "../pokemon.h"
#include <fstream>
#include <memory>

namespace {

const char* kSaveFile = "pet_save.txt";

} // namespace

namespace save_game {

bool save_exists() {
    std::ifstream input(kSaveFile);
    return input.good();
}

void write_save(const PlayerState& player) {
    std::ofstream output(kSaveFile, std::ios::trunc);
    output << player.name << '\n';
    output << player.money << ' ' << player.map_id << ' ' << player.x << ' ' << player.y << ' '
           << static_cast<int>(player.facing) << ' ' << player.badges << '\n';

    output << player.bag.size() << '\n';
    for (const auto& entry : player.bag) {
        output << entry.first << ' ' << entry.second << '\n';
    }

    output << player.flags.size() << '\n';
    for (const auto& entry : player.flags) {
        output << entry.first << ' ' << (entry.second ? 1 : 0) << '\n';
    }

    output << player.party.size() << '\n';
    for (const auto& monster : player.party) {
        output << monster->species_id << ' ' << monster->level << ' ' << monster->current_hp << ' '
               << monster->nickname << ' ' << monster->move_ids.size();
        for (int move_id : monster->move_ids) {
            output << ' ' << move_id;
        }
        output << '\n';
    }
}

bool load_save(PlayerState& player) {
    std::ifstream input(kSaveFile);
    if (!input.good()) {
        return false;
    }

    PlayerState loaded;
    int facing = 0;
    input >> loaded.name;
    input >> loaded.money >> loaded.map_id >> loaded.x >> loaded.y >> facing >> loaded.badges;
    loaded.facing = static_cast<Direction>(facing);

    size_t bag_size = 0;
    input >> bag_size;
    for (size_t i = 0; i < bag_size; ++i) {
        int item_id = 0;
        int count = 0;
        input >> item_id >> count;
        loaded.bag[item_id] = count;
    }

    size_t flag_size = 0;
    input >> flag_size;
    for (size_t i = 0; i < flag_size; ++i) {
        std::string key;
        int value = 0;
        input >> key >> value;
        loaded.flags[key] = (value != 0);
    }

    size_t party_size = 0;
    input >> party_size;
    for (size_t i = 0; i < party_size; ++i) {
        int species_id = 0;
        int level = 0;
        int current_hp = 0;
        std::string nickname;
        size_t move_count = 0;
        input >> species_id >> level >> current_hp >> nickname >> move_count;

        auto monster = std::make_shared<Pokemon>(species_id, level);
        monster->nickname = nickname;
        monster->current_hp = current_hp;
        monster->move_ids.clear();
        for (size_t move_index = 0; move_index < move_count; ++move_index) {
            int move_id = 0;
            input >> move_id;
            monster->move_ids.push_back(move_id);
        }
        loaded.party.push_back(monster);
    }

    if (!input.fail()) {
        player = loaded;
        return true;
    }

    return false;
}

PlayerState create_new_game() {
    PlayerState player;
    player.name = "RED";
    player.money = 3000;
    player.map_id = 0;
    player.x = 3;
    player.y = 3;
    player.facing = Direction::Down;
    player.badges = 0;
    player.bag[0] = 2;
    player.flags.clear();
    player.party.clear();
    player.party.push_back(std::make_shared<Pokemon>(0, 5));
    return player;
}

} // namespace save_game
