#pragma once

#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_surface.h"
#include "template/ecs_system.hpp"

#include "../component/visible.hpp"
#include "../component/position.hpp"

#include "../../core/camera.hpp"
#include "../../core/manager/render_manager.hpp"

inline float lengthdir_x(float len, float dir_rad) { return len * std::cos(dir_rad); }
inline float lengthdir_y(float len, float dir_rad) { return len * std::sin(dir_rad); }

class weapon_render_system : public ecs_system {
public:
    void update(entt::registry& reg) override {
        auto view = reg.view<Position, WeaponViewer>();

        view.each([&reg](
            auto entity, const Position& pos, const WeaponViewer& wep_view
        ) {
        
        SDL_FlipMode flip = wep_view.right ? SDL_FLIP_VERTICAL : SDL_FLIP_NONE;
        SDL_FPoint origin = wep_view.right ? SDL_FPoint{
            wep_view.origin.x, wep_view.texture_rect.h - wep_view.origin.y} : wep_view.origin;

        SDL_FRect dst = {
            ntcpp::camera::get_instance().world_coord_to_camera(
                pos.x + lengthdir_x(-wep_view.wkick, ntcpp::vec2::deg_to_rad(wep_view.angle_deg)), false
            ) - origin.x,
            ntcpp::camera::get_instance().world_coord_to_camera(
                pos.y + lengthdir_y(-wep_view.wkick, ntcpp::vec2::deg_to_rad(wep_view.angle_deg)),
                true
            ) - origin.y,
            wep_view.texture_rect.w, wep_view.texture_rect.h
        };
        char z_layer = wep_view.angle_deg <= 0 ? 1 : 3;

        ntcpp::render_manager::get_instance().push({
            wep_view.texture_rect, dst, origin, flip,
             wep_view.angle_deg, wep_view.texture_id, z_layer
        });

        });
    }
};
