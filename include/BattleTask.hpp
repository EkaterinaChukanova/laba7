#ifndef BATTLE_TASK_HPP
#define BATTLE_TASK_HPP

#include <memory>

class NPC;

struct BattleTask {
    std::weak_ptr<NPC> npc1;
    std::weak_ptr<NPC> npc2;
};

#endif