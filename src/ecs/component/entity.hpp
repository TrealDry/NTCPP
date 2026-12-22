#ifndef NUCLEAR_THRONE_CPP_ENTITY_HPP
#define NUCLEAR_THRONE_CPP_ENTITY_HPP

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

struct Weapon {};

#endif
