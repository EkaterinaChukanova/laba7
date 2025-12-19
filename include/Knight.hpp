#ifndef KNIGHT_HPP
#define KNIGHT_HPP

#include "NPC.hpp"

class Knight : public NPC {
public:
    Knight(const std::string& name, int x, int y);
    void fight(NPC& other) override;
    void accept_fighter(NPC& fighter) override;
};

#endif