#ifndef PET_ITEMS_DATA_H
#define PET_ITEMS_DATA_H

#include <string>
#include <vector>

struct ItemData {
    int id;
    std::string name;
    int price;
    int heal_amount;
    std::string description;
};

inline const std::vector<ItemData>& get_item_database() {
    static const std::vector<ItemData> items = {
        {0, "Potion", 300, 20, "Restores 20 HP."},
    };
    return items;
}

inline const ItemData& get_item(int id) {
    return get_item_database().at(id);
}

#endif // PET_ITEMS_DATA_H
