#pragma once

#include "SDL3/SDL_stdinc.h"
#include "template/ecs_system.hpp"

#include "../component/entity.hpp"
#include "../component/movement.hpp"
#include "../component/position.hpp"

#include "../../math/vec2.hpp"
#include "../../core/manager/obj_manager.hpp"
#include "../../core/manager/collision_manager.hpp"

class ai_container_system : public ecs_system {
public:
    void update(entt::registry& reg) override {
        auto view = reg.view<AIContainer, Position, Movement, WantMove>();

        view.each([](auto entity, AIContainer& ai_cont, Position& pos, Movement& mov, WantMove& want_mov){
        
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
                            mov.speed = 0.4;

                            auto dir = ntcpp::vec2::normalize_angle(
                                ntcpp::vec2::get_angle(my_pos, target) + (SDL_randf() * 180.f) - 90.f
                            );
                            want_mov.normalized_x = dir.x;
                            want_mov.normalized_y = dir.y;

                            ai_cont.walk_timer = 10 + SDL_rand(10);
                        }
                    // близкая дистанция
                    } else {
                        mov.speed = 0.4;

                        auto dir = ntcpp::vec2::normalize_angle(
                            ntcpp::vec2::get_angle(my_pos, target) + (SDL_randf() * 20.f) - 10.f
                        );
                        want_mov.normalized_x = dir.x;
                        want_mov.normalized_y = dir.y;

                        ai_cont.walk_timer = 40 + SDL_rand(10);
                    }
                } else {

                }
            } else if (SDL_rand(10) < 1) {
                ;
            }
        }

        if (ai_cont.walk_timer > 0) {
            ai_cont.walk_timer -= 1;

            if (ai_cont.walk_timer == 0) {  // stop
                want_mov.normalized_x = 0.f;
                want_mov.normalized_y = 0.f;
            }
        }

        })
    }
};