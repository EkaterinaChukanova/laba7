#ifndef FACTORY_HPP
#define FACTORY_HPP

#include "NPC.hpp"
#include <memory>
#include <string>
#include <vector>

class NPCFactory {
public:
    static std::unique_ptr<NPC> create_npc(NPC::Type type, const std::string& name, int x, int y);
    static std::vector<std::unique_ptr<NPC>> load_all(const std::string& filename);
};

#endif