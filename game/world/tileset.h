#ifndef PET_TILESET_H
#define PET_TILESET_H

#include "../../engine/core/types.h"
#include <array>



namespace tileset {
    // REAL EMERALD GRASS (Proper Hoenn Green: #80D010)
    inline TilePixels get_grass() {
        TilePixels t;
        t.data.fill({128, 208, 16});
        return t;
    }

    // EMERALD TREE (Canopy: #208030)
    inline TilePixels get_tree_top() {
        TilePixels t;
        t.data.fill({0, 0, 0});
        for (int y = 0; y < TILE_SIZE; y++) {
            for (int x = 0; x < TILE_SIZE; x++) {
                if ((x-16)*(x-16) + (y-16)*(y-16) < 14*14)
                    t.data[y * TILE_SIZE + x] = {32, 128, 48};
            }
        }
        return t;
    }

    // HOUSE WALL (#F8F8F8)
    inline TilePixels get_house_wall() {
        TilePixels t;
        t.data.fill({248, 248, 248});
        return t;
    }

    // HOUSE ROOF (#D04030)
    inline TilePixels get_house_roof() {
        TilePixels t;
        t.data.fill({208, 64, 48});
        return t;
    }

    // PATH (#D0B070)
    inline TilePixels get_path() {
        TilePixels t;
        t.data.fill({208, 176, 112});
        return t;
    }
}

#endif // PET_TILESET_H
