#ifndef RAIDER_HPP
#define RAIDER_HPP

#include "NPC.hpp"

class Raider : public NPC {
public:
    Raider(const std::string& name, int x, int y);
    void fight(NPC& other) override;
    void accept_fighter(NPC& fighter) override;
};

#endif