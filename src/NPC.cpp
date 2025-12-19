#include "NPC.hpp"
#include <algorithm>
#include <cmath>

std::mt19937 NPC::rng(std::random_device{}());

NPC::NPC(const std::string& name, int x, int y, Type t)
    : name(name), x(x), y(y), type(t), alive(true) {
    x = std::clamp(x, 0, 99);
    y = std::clamp(y, 0, 99);
}

const std::string& NPC::get_name() const { return name; }
int NPC::get_x() const { return x; }
int NPC::get_y() const { return y; }
NPC::Type NPC::get_type() const { return type; }
bool NPC::is_alive() const { return alive; }
void NPC::die() { alive = false; }

void NPC::move(int dx, int dy) {
    if (!alive) return;
    x = std::clamp(x + dx, 0, 99);
    y = std::clamp(y + dy, 0, 99);
}

int NPC::get_walk_distance() const {
    switch (type) {
        case Type::Raider: return 10;
        case Type::Elf:    return 10;
        case Type::Knight: return 30;
        default: return 10;
    }
}

int NPC::get_kill_distance() const {
    switch (type) {
        case Type::Raider: return 10;
        case Type::Elf:    return 50;
        case Type::Knight: return 10;
        default: return 10;
    }
}

bool NPC::in_kill_range(const NPC& other) const {
    if (!alive || !other.alive) return false;
    int dx = x - other.x;
    int dy = y - other.y;
    int dist_sq = dx*dx + dy*dy;
    int k = get_kill_distance();
    return dist_sq <= k*k;
}

char NPC::get_symbol() const {
    switch (type) {
        case Type::Raider: return 'A';
        case Type::Elf:    return 'E';
        case Type::Knight: return 'K';
        default: return '?';
    }
}