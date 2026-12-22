#pragma once

#include "../../core/camera.hpp"
#include "../../core/game.hpp"
#include "../../core/manager/render_manager.hpp"
#include "../../core/manager/texture_manager.hpp"

#include "template/ecs_system.hpp"

#include "../component/position.hpp"
#include "../component/visible.hpp"

class sprite_render_system : public ecs_system {
public:
    void update(entt::registry& reg) override {
        auto view = reg.view<Position, Sprite>();

        SDL_Renderer* render = ntcpp::game::get_instance().m_renderer;

        view.each([&](auto entity, const Position& pos, const Sprite& spr) {
            if (spr.hide) return;

            SDL_FPoint offseted_pos{
                pos.x - spr.origin.x, pos.y - spr.origin.y
            };

            SDL_FRect dst;

            if (spr.ignore_camera) {
                dst = SDL_FRect{
                    offseted_pos.x,
                    offseted_pos.y,
                    spr.texture_rect.w,
                    spr.texture_rect.h
                };
            } else {
                dst = SDL_FRect{
                    ntcpp::camera::get_instance().world_coord_to_camera(offseted_pos.x, false),
                    ntcpp::camera::get_instance().world_coord_to_camera(offseted_pos.y, true),
                    spr.texture_rect.w,
                    spr.texture_rect.h
                };
            }

            ntcpp::render_manager::get_instance().push({
                spr.texture_rect, dst, spr.origin, 
                spr.flip, spr.rotation_deg, spr.texture_id, spr.z_layer
            });
        });
    }
};
