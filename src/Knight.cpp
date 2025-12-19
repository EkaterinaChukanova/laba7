#include "Knight.hpp"
#include "Raider.hpp"
#include "Elf.hpp"
#include <random>

Knight::Knight(const std::string& name, int x, int y)
    : NPC(name, x, y, Type::Knight) {}

void Knight::fight(NPC& other) {
    other.accept_fighter(*this);
}

void Knight::accept_fighter(NPC& fighter) {
    if (auto raider = dynamic_cast<Raider*>(&fighter)) {
        raider->die();
    } else if (auto elf = dynamic_cast<Elf*>(&fighter)) {
        this->die();
    } else if (auto knight = dynamic_cast<Knight*>(&fighter)) {
        int a = std::uniform_int_distribution<int>(1,6)(NPC::rng());
        int b = std::uniform_int_distribution<int>(1,6)(NPC::rng());
        if (a > b) knight->die();
        else if (b > a) this->die();
    }
}