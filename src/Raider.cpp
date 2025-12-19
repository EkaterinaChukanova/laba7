#include "Raider.hpp"
#include "Elf.hpp"
#include "Knight.hpp"
#include <random>

Raider::Raider(const std::string& name, int x, int y)
    : NPC(name, x, y, Type::Raider) {}

void Raider::fight(NPC& other) {
    other.accept_fighter(*this);
}

void Raider::accept_fighter(NPC& fighter) {
    if (auto elf = dynamic_cast<Elf*>(&fighter)) {
        elf->die();
    } else if (auto knight = dynamic_cast<Knight*>(&fighter)) {
        this->die();
    } else if (auto raider = dynamic_cast<Raider*>(&fighter)) {
        int a = std::uniform_int_distribution<int>(1,6)(NPC::rng());
        int b = std::uniform_int_distribution<int>(1,6)(NPC::rng());
        if (a > b) raider->die();
        else if (b > a) this->die();
    }
}