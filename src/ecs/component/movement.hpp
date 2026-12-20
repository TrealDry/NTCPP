#pragma once

struct WantMove {
    float normalized_x;
    float normalized_y;

    inline bool on_move() {
        return normalized_x != 0.f || normalized_y != 0.f;
    }
};

struct Movement {
    float vel_x;
    float vel_y;

    float acceleration;
    float max_speed;
    float friction;

    inline bool on_move() {
        return vel_x != 0.f || vel_y != 0.f;
    }

    void set_velocity(float dir_x, float dir_y, float speed) {
        vel_x = dir_x * speed;
        vel_y = dir_y * speed;
    }

    void motion_add(float dir_x, float dir_y, float force) {
        vel_x += dir_x * force;
        vel_y += dir_y * force; 
    }
};

struct JustMove {};
struct MoveAndCollideWall {
    bool bounce;
};
