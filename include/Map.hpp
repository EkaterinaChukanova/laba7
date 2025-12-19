#ifndef MAP_HPP
#define MAP_HPP

#include <vector>
#include <memory>

class NPC;

class Map {
public:
    static constexpr int W = 100, H = 100;
    void update(const std::vector<std::unique_ptr<NPC>>& npcs);
    void print() const;
private:
    std::vector<std::vector<char>> grid{H, std::vector<char>(W, '.')};
};

#endif