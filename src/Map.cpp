#include "Map.hpp"
#include "NPC.hpp"
#include <iostream>

void Map::update(const std::vector<std::unique_ptr<NPC>>& npcs) {
    for (auto& row : grid) std::fill(row.begin(), row.end(), '.');
    for (const auto& npc : npcs) {
        if (npc && npc->is_alive()) {
            int x = npc->get_x(), y = npc->get_y();
            if (x >= 0 && x < W && y >= 0 && y < H) {
                grid[y][x] = npc->get_symbol();
            }
        }
    }
}

void Map::print() const {
    std::cout << "\033[2J\033[1;1H";
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            std::cout << grid[i][j];
        }
        std::cout << "\n";
    }
    std::cout.flush();
}