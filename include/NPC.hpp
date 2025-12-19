#ifndef NPC_HPP
#define NPC_HPP

#include <string>
#include <random>
#include <memory>

class Raider;
class Elf;
class Knight;

class NPC {
public:
    enum class Type { Raider, Elf, Knight };
    static std::mt19937 rng;

    NPC(const std::string& name, int x, int y, Type type);
    virtual ~NPC() = default;

    const std::string& get_name() const;
    int get_x() const;
    int get_y() const;
    Type get_type() const;
    bool is_alive() const;
    void die();

    void move(int dx, int dy);
    int get_walk_distance() const;
    int get_kill_distance() const;
    bool in_kill_range(const NPC& other) const;

    virtual void fight(NPC& other) = 0;
    virtual void accept_fighter(NPC& fighter) = 0;

    char get_symbol() const;

protected:
    std::string name;
    int x, y;
    Type type;
    bool alive;
};

#endif