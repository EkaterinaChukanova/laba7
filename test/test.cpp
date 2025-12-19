#include <gtest/gtest.h>
#include <cmath>
#include <random>


bool in_kill_range(int x1, int y1, int x2, int y2, int kill_dist) {
    int dx = x1 - x2;
    int dy = y1 - y2;
    return dx*dx + dy*dy <= kill_dist * kill_dist;
}

TEST(KillRangeTest, SamePoint) {
    EXPECT_TRUE(in_kill_range(0, 0, 0, 0, 10));
}

TEST(KillRangeTest, OnBoundary) {
    EXPECT_TRUE(in_kill_range(0, 0, 10, 0, 10));
    EXPECT_TRUE(in_kill_range(0, 0, 0, 10, 10));
    EXPECT_TRUE(in_kill_range(0, 0, 7, 7, 10));
}

TEST(KillRangeTest, OutsideBoundary) {
    EXPECT_FALSE(in_kill_range(0, 0, 11, 0, 10));
    EXPECT_FALSE(in_kill_range(0, 0, 8, 8, 10));
}

struct NPCParams {
    int walk_dist;
    int kill_dist;
};

NPCParams get_params(const std::string& type) {
    if (type == "Bandit") return {10, 10};
    if (type == "Elf")    return {10, 50};
    if (type == "Knight") return {30, 10};
    throw std::invalid_argument("Unknown type");
}

TEST(ParamsTest, Bandit) {
    auto p = get_params("Bandit");
    EXPECT_EQ(p.walk_dist, 10);
    EXPECT_EQ(p.kill_dist, 10);
}

TEST(ParamsTest, Elf) {
    auto p = get_params("Elf");
    EXPECT_EQ(p.walk_dist, 10);
    EXPECT_EQ(p.kill_dist, 50);
}

TEST(ParamsTest, Knight) {
    auto p = get_params("Knight");
    EXPECT_EQ(p.walk_dist, 30);
    EXPECT_EQ(p.kill_dist, 10);
}

enum class Type { Bandit, Elf, Knight };

bool attacker_wins(Type attacker, Type defender) {
    if (attacker == Type::Bandit && defender == Type::Elf) return true;
    if (attacker == Type::Elf && defender == Type::Knight) return true;
    if (attacker == Type::Knight && defender == Type::Bandit) return true;
    if (defender == Type::Bandit && attacker == Type::Elf) return false;
    if (defender == Type::Elf && attacker == Type::Knight) return false;
    if (defender == Type::Knight && attacker == Type::Bandit) return false;
    return false;
}

TEST(BattleTest, BanditVsElf) {
    EXPECT_TRUE(attacker_wins(Type::Bandit, Type::Elf));
    EXPECT_FALSE(attacker_wins(Type::Elf, Type::Bandit));
}

TEST(BattleTest, ElfVsKnight) {
    EXPECT_TRUE(attacker_wins(Type::Elf, Type::Knight));
    EXPECT_FALSE(attacker_wins(Type::Knight, Type::Elf));
}

TEST(BattleTest, KnightVsBandit) {
    EXPECT_TRUE(attacker_wins(Type::Knight, Type::Bandit));
    EXPECT_FALSE(attacker_wins(Type::Bandit, Type::Knight));
}

int roll_d6() {
    static std::mt19937 rng(42);
    static std::uniform_int_distribution<int> dist(1, 6);
    return dist(rng);
}

TEST(DiceTest, Range) {
    for (int i = 0; i < 100; ++i) {
        int r = roll_d6();
        EXPECT_GE(r, 1);
        EXPECT_LE(r, 6);
    }
}

std::pair<int, int> clamp_to_map(int x, int y) {
    x = std::max(0, std::min(99, x));
    y = std::max(0, std::min(99, y));
    return {x, y};
}

TEST(MapTest, Clamping) {
    auto [x, y] = clamp_to_map(50, 50);
    EXPECT_EQ(x, 50); EXPECT_EQ(y, 50);

    std::tie(x, y) = clamp_to_map(-10, 150);
    EXPECT_EQ(x, 0); EXPECT_EQ(y, 99);

    std::tie(x, y) = clamp_to_map(200, -5);
    EXPECT_EQ(x, 99); EXPECT_EQ(y, 0);
}