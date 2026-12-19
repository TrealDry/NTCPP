#pragma once

#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_stdinc.h"
#include "SDL3/SDL_surface.h"
#include "template/ecs_system.hpp"

#include "../component/hitbox.hpp"
#include "../component/entity.hpp"
#include "../component/visible.hpp"
#include "../component/movement.hpp"
#include "../component/position.hpp"
 
#include "../../math/vec2.hpp"
#include "../../core/manager/obj_manager.hpp"
#include "../../core/manager/collision_manager.hpp"

inline ntcpp::vec2 get_dir(ntcpp::vec2 src, ntcpp::vec2 dst, float deg_offset) {
    return ntcpp::vec2::normalize_angle(
        ntcpp::vec2::deg_to_rad(
            ntcpp::vec2::rad_to_deg(ntcpp::vec2::get_angle(src, dst)) + deg_offset
        )
    );
}

class ai_container_system : public ecs_system {
public:
    void update(entt::registry& reg) override {
        auto view = reg.view<AIContainer, Position, Movement, WantMove, Sprite, RectHitbox>();

        view.each([](auto entity, AIContainer& ai_cont, Position& pos, Movement& mov, 
                          WantMove& want_mov, Sprite& spr, RectHitbox& hbox) 
        {

        if (ai_cont.id == AIContainerID::none) return;

        ai_cont.timer -= 1;
        if (ai_cont.timer <= 0) {
            ai_cont.timer = 20 + SDL_rand(10);
            
            // думаю желательно иметь ссылку, а не фиксированную точку, но я хз
            // TODO отвязать targer конкретно от конкретного игрока
            ntcpp::vec2 target = ntcpp::obj_manager::get_instance().m_player.get_pos();
            ntcpp::vec2 my_pos = {pos.x, pos.y};

            // if target is exist
            if (true) {
                // if нет стенок между таргетом
                if (!ntcpp::collision_manager::has_wall_line(my_pos, target)) {
                    // if дальная дистанция
                    if (ntcpp::vec2::distance(my_pos, target) > 48.f) {
                        if (SDL_rand(4) < 1) {
                            ;  // выстрел!
                            ai_cont.timer = 20 + SDL_rand(5);
                        } else {
                            mov.speed = 0.4f;

                            auto dir = get_dir(
                                my_pos, target, SDL_randf() * 180.f - 90.f
                            );

                            want_mov.normalized_x = dir.x;
                            want_mov.normalized_y = dir.y;

                            ai_cont.walk_timer = 10 + SDL_rand(10);
                            // TODO gunangle = dir
                        }
                    // близкая дистанция
                    } else {
                        mov.speed = 0.4f;

                        auto dir = get_dir(
                            target, my_pos, SDL_randf() * 20.f - 10.f
                        );
                        want_mov.normalized_x = dir.x;
                        want_mov.normalized_y = dir.y;

                        ai_cont.walk_timer = 40 + SDL_rand(10);
                        // TODO gunangle = dir
                    }

                    if (target.x < my_pos.x) spr.flip = SDL_FLIP_HORIZONTAL;
                    else if (target.x > my_pos.x) spr.flip = SDL_FLIP_NONE;
                    
                } else if (SDL_rand(4) < 1) {
                    mov.speed = 0.4f;

                    auto dir = ntcpp::vec2::normalize_angle(
                        ntcpp::vec2::deg_to_rad(SDL_randf() * 360.f)
                    );
                    want_mov.normalized_x = dir.x;
                    want_mov.normalized_y = dir.y;

                    ai_cont.walk_timer = 20 + SDL_rand(10);

                    ai_cont.timer = ai_cont.walk_timer + 10 + SDL_rand(30);
                    // TODO gunangle = dir

                    if (dir.x > 0) spr.flip = SDL_FLIP_NONE;
                    else if (dir.x < 0) spr.flip = SDL_FLIP_HORIZONTAL;
                }
            } else if (SDL_rand(10) < 1) {
                // пока что никогда не выполняется!
                // это дубликат кода выше!!
                mov.speed = 0.4f;

                auto dir = ntcpp::vec2::normalize_angle(
                    ntcpp::vec2::deg_to_rad(SDL_randf() * 360.f)
                );
                want_mov.normalized_x = dir.x;
                want_mov.normalized_y = dir.y;

                ai_cont.walk_timer = 20 + SDL_rand(10);

                ai_cont.timer = ai_cont.walk_timer + 10 + SDL_rand(30);
                // TODO gunangle = dir

                if (dir.x > 0) spr.flip = SDL_FLIP_NONE;
                else if (dir.x < 0) spr.flip = SDL_FLIP_HORIZONTAL;
            }
        }

        if (ai_cont.walk_timer > 0) {
            ai_cont.walk_timer -= 1;

            mov.speed += 0.8;
            if (mov.speed > 3) mov.speed = 3;

            if (ai_cont.walk_timer <= 0) {  // stop
                ai_cont.walk_timer = 0;
                mov.speed = 0.f;
            }
        }

        SDL_FRect player_hitbox = ntcpp::obj_manager::get_instance().m_player.get_global_hitbox();
        SDL_FRect own_hitbox = vec2_addiction(hbox.rect, {pos.x, pos.y});
        SDL_FRect result;

        if (SDL_GetRectIntersectionFloat(&player_hitbox, &own_hitbox, &result)) {
            mov.speed = 1.f;

            auto dir = get_dir(
                ntcpp::obj_manager::get_instance().m_player.get_pos(),
                 {pos.x, pos.y}, 0.f
            );
            want_mov.normalized_x = dir.x;
            want_mov.normalized_y = dir.y;
        }

        });
    }
};