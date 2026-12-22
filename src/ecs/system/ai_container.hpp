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

inline float get_angle_deg(ntcpp::vec2 normalized) {
    return ntcpp::vec2::rad_to_deg(std::atan2(normalized.y, normalized.x));
}

class ai_container_system : public ecs_system {
public:
    void update(entt::registry& reg) override {
        auto view = reg.view<AIContainer, Position, Movement, WantMove, Sprite, RectHitbox, WeaponViewer>();

        view.each([](
            auto entity, AIContainer& ai_cont, Position& pos, Movement& mov, 
            WantMove& want_mov, Sprite& spr, RectHitbox& hbox, WeaponViewer& wep_view
        ) {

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
                            auto dir = get_dir(
                                my_pos, target, SDL_randf() * 180.f - 90.f
                            );
                            mov.set_velocity(dir.x, dir.y, 0.4f);
                            want_mov.normalized_x = dir.x;
                            want_mov.normalized_y = dir.y;

                            ai_cont.walk_timer = 10 + SDL_rand(10);
                            wep_view.angle_deg = get_angle_deg(dir);
                        }
                    // близкая дистанция
                    } else {
                        auto dir = get_dir(
                            target, my_pos, SDL_randf() * 20.f - 10.f
                        );
                        mov.set_velocity(dir.x, dir.y, 0.4f);
                        want_mov.normalized_x = dir.x;
                        want_mov.normalized_y = dir.y;

                        ai_cont.walk_timer = 40 + SDL_rand(10);
                        wep_view.angle_deg = get_angle_deg(dir);
                    }

                    if (target.x < my_pos.x) {
                        spr.flip = SDL_FLIP_HORIZONTAL;
                        wep_view.right = true;
                    }
                    else if (target.x > my_pos.x) {
                        spr.flip = SDL_FLIP_NONE;
                        wep_view.right = false;
                    }
                    
                } else if (SDL_rand(4) < 1) {
                    auto dir = ntcpp::vec2::normalize_angle(
                        ntcpp::vec2::deg_to_rad(SDL_randf() * 360.f)
                    );
                    mov.set_velocity(dir.x, dir.y, 0.4f);
                    want_mov.normalized_x = dir.x;
                    want_mov.normalized_y = dir.y;

                    ai_cont.walk_timer = 20 + SDL_rand(10);

                    ai_cont.timer = ai_cont.walk_timer + 10 + SDL_rand(30);
                    wep_view.angle_deg = get_angle_deg(dir);

                    if (dir.x > 0) {
                        spr.flip = SDL_FLIP_NONE;
                        wep_view.right = false;
                    }
                    else if (dir.x < 0) {
                        spr.flip = SDL_FLIP_HORIZONTAL;
                        wep_view.right = true;
                    }
                }
            } else if (SDL_rand(10) < 1) {
                // пока что никогда не выполняется!
                // это дубликат кода выше!!
                auto dir = ntcpp::vec2::normalize_angle(
                    ntcpp::vec2::deg_to_rad(SDL_randf() * 360.f)
                );
                mov.set_velocity(dir.x, dir.y, 0.4f);
                want_mov.normalized_x = dir.x;
                want_mov.normalized_y = dir.y;

                ai_cont.walk_timer = 20 + SDL_rand(10);

                ai_cont.timer = ai_cont.walk_timer + 10 + SDL_rand(30);
                wep_view.angle_deg = get_angle_deg(dir);

                if (dir.x > 0) {
                    spr.flip = SDL_FLIP_NONE;
                    wep_view.right = false;
                }
                else if (dir.x < 0) {
                    spr.flip = SDL_FLIP_HORIZONTAL;
                    wep_view.right = true;
                }
            }
        }

        if (ai_cont.walk_timer > 0) {
            ai_cont.walk_timer -= 1;

            if (ai_cont.walk_timer <= 0) {  // stop
                ai_cont.walk_timer = 0;
                want_mov.normalized_x = 0.f;
                want_mov.normalized_y = 0.f;
            }
        }

        SDL_FRect player_hitbox = ntcpp::obj_manager::get_instance().m_player.get_global_hitbox();
        SDL_FRect own_hitbox = vec2_addiction(hbox.rect, {pos.x, pos.y});
        SDL_FRect result;

        if (SDL_GetRectIntersectionFloat(&player_hitbox, &own_hitbox, &result)) {
            auto dir = get_dir(
                ntcpp::obj_manager::get_instance().m_player.get_pos(),
                 {pos.x, pos.y}, 0.f
            );
            mov.motion_add(dir.x, dir.y, 1.f);
        }

        });
    }
};