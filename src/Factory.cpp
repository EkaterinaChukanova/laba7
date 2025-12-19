#include "Factory.hpp"
#include "Raider.hpp"
#include "Elf.hpp"
#include "Knight.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

std::unique_ptr<NPC> NPCFactory::create_npc(NPC::Type type, const std::string& name, int x, int y) {
    switch (type) {
        case NPC::Type::Raider: return std::make_unique<Raider>(name, x, y);
        case NPC::Type::Elf:    return std::make_unique<Elf>(name, x, y);
        case NPC::Type::Knight: return std::make_unique<Knight>(name, x, y);
        default: throw std::invalid_argument("Unknown NPC type");
    }
}

std::vector<std::unique_ptr<NPC>> NPCFactory::load_all(const std::string& filename) {
    std::vector<std::unique_ptr<NPC>> npcs;
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    std::string line;
    int n = 0;
    while (std::getline(file, line)) {
        ++n;
        if (line.empty() || line[0] == '#') continue;
        std::istringstream iss(line);
        std::string type_str, name;
        int x, y;
        if (!(iss >> type_str >> name >> x >> y)) {
            throw std::runtime_error("Invalid line " + std::to_string(n) + ": " + line);
        }
        NPC::Type type;
        if (type_str == "Raider") type = NPC::Type::Raider;
        else if (type_str == "Elf") type = NPC::Type::Elf;
        else if (type_str == "Knight") type = NPC::Type::Knight;
        else throw std::runtime_error("Unknown type on line " + std::to_string(n) + ": " + type_str);
        npcs.push_back(create_npc(type, name, x, y));
    }
    return npcs;
}