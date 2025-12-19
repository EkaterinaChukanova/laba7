#include "Elf.hpp"
#include "Raider.hpp"
#include "Knight.hpp"
#include <random>

Elf::Elf(const std::string& name, int x, int y)
    : NPC(name, x, y, Type::Elf) {}

void Elf::fight(NPC& other) {
    other.accept_fighter(*this);
}

void Elf::accept_fighter(NPC& fighter) {
    if (auto raider = dynamic_cast<Raider*>(&fighter)) {
        this->die();
    } else if (auto knight = dynamic_cast<Knight*>(&fighter)) {
        knight->die();
    } else if (auto elf = dynamic_cast<Elf*>(&fighter)) {
        int a = std::uniform_int_distribution<int>(1,6)(NPC::rng());
        int b = std::uniform_int_distribution<int>(1,6)(NPC::rng());
        if (a > b) elf->die();
        else if (b > a) this->die();
    }
}