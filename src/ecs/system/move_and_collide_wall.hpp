#pragma once

#include "template/ecs_system.hpp"

#include "../../core/manager/collision_manager.hpp"

#include "../component/position.hpp"
#include "../component/movement.hpp"
#include "../component/hitbox.hpp"

inline void reflect(float& vx, float& vy, float nx, float ny) {
    float dot = vx * nx + vy * ny;
    if (dot >= 0.f) return;  // вектор уже направлен от стены

    // v' = v - 2(v·n)n
    vx = vx - 2.f * dot * nx;
    vy = vy - 2.f * dot * ny;
}

class move_and_collide_wall_system : public ecs_system {
public:
    void update(entt::registry& reg) override {
        auto view = reg.view<Movement, RectHitbox, Position, MoveAndCollideWall>();
        auto edit_want_mov_view = reg.view<Movement, WantMove>();

        view.each([](
            auto entity, Movement& mov, const RectHitbox& hitbox,
            Position& pos, const MoveAndCollideWall& move_n_coll
        ) {

        if (move_n_coll.bounce && ntcpp::collision_manager::wall_collided(
            ntcpp::collision_manager::get_global_hitbox(
                pos.x, pos.y, hitbox.rect
            )
        )) {
            return;
        }

        for (int i = 0; i < 2; i++) { // i = 0 is x, i = 1 is y
            float step = (i == 0) ? mov.vel_x : mov.vel_y;
            if (move_n_coll.bounce && step == 0.f) continue;

            float prev_pos = (i == 0) ? pos.x : pos.y;

            if (i == 0) pos.x += step;
            else        pos.y += step;

            // проверка столкновения в следующей позиции
            auto wall_collided = ntcpp::collision_manager::wall_collided(
                ntcpp::collision_manager::get_global_hitbox(pos.x, pos.y, hitbox.rect)
            );

            if (wall_collided) {
                if (move_n_coll.bounce) {
                    if (i == 0) pos.x = prev_pos;
                    else        pos.y = prev_pos;

                    // нормаль контакта
                    float nx = (i == 0) ? ((step > 0.f) ? -1.f : 1.f) : 0.f;
                    float ny = (i == 1) ? ((step > 0.f) ? -1.f : 1.f) : 0.f;

                    reflect(mov.vel_x, mov.vel_y, nx, ny);
                } else {
                    float overlapX = wall_collided.value().second.w;
                    float overlapY = wall_collided.value().second.h;

                    if (i == 0) {
                        pos.x -= (step > 0.f) ? overlapX : -overlapX;
                        mov.vel_x = 0;
                    } else {
                        pos.y -= (step > 0.f) ? overlapY : -overlapY;
                        mov.vel_y = 0;
                    }
                }
            }
        }
        });

        edit_want_mov_view.each([](
            auto entity, Movement& mov, WantMove& want_mov
        ) {
            if (!want_mov.on_move()) return;

            auto normalize_vec = ntcpp::vec2::normalize({mov.vel_x, mov.vel_y});
            want_mov.normalized_x = normalize_vec.x;
            want_mov.normalized_y = normalize_vec.y;
        });
    }
};