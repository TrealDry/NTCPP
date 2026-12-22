#pragma once

#include <cstdint>

struct Health {
    int value;
    int max_value;
    bool is_alive;
};

struct Entity {};

enum class AIContainerID {
    none, bandit
};

struct AIContainer {
    AIContainerID id;
    int timer;
    int walk_timer;
};

struct Weapon {  // on floor
    uint16_t id;
};
struct WeaponContainer {  // for player
    uint16_t first;
    uint16_t second;
};
