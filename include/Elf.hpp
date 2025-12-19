#ifndef ELF_HPP
#define ELF_HPP

#include "NPC.hpp"

class Elf : public NPC {
public:
    Elf(const std::string& name, int x, int y);
    void fight(NPC& other) override;
    void accept_fighter(NPC& fighter) override;
};

#endif