#pragma once

#include "template/ecs_system.hpp"

#include "../component/movement.hpp"

class velocity_calc_system : public ecs_system {
public:
    void update(entt::registry& reg) override {
        auto add_acceleration_view = reg.view<Movement, WantMove>();
        auto movement_view = reg.view<Movement>();

        add_acceleration_view.each([&](auto entity, Movement& mov, const WantMove& want_mov) {
           mov.vel_x += want_mov.normalized_x * mov.acceleration;
           mov.vel_y += want_mov.normalized_y * mov.acceleration;
        });

        movement_view.each([&](auto entity, Movement& mov) {
            if (!mov.on_move()) return;

            // speed limit
            float current_speed = std::hypot(mov.vel_x, mov.vel_y);
            if (current_speed > mov.max_speed) {
                float scale = mov.max_speed / current_speed;
                mov.vel_x *= scale;
                mov.vel_y *= scale;
                current_speed = mov.max_speed;
            }

            // friction
            if (current_speed > 0.f) {
                float new_speed = std::fmax(0.f, current_speed - mov.friction);
                float friction_scale = new_speed / current_speed;
                mov.vel_x *= friction_scale;
                mov.vel_y *= friction_scale;
            }
        });
    }
};
