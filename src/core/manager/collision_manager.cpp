#include "SDL3/SDL_rect.h"
#include "obj_manager.hpp"
#include "collision_manager.hpp"
#include "../../objects/terrain/wall/wall.hpp"

namespace ntcpp {
    std::optional<std::pair<wall*, SDL_FRect>> collision_manager::wall_collided(SDL_FRect hitbox) {
        for (auto& _wall : obj_manager::get_instance().m_terrain.get_walls()) {
            SDL_FRect result;
            SDL_FRect global_hitbox = _wall.get_global_hitbox();

            if (SDL_GetRectIntersectionFloat(&hitbox, &global_hitbox, &result)) {
                if (result.w == 0 || result.h == 0) continue;

                return std::pair{&_wall, result};
            }
        }

        return std::nullopt;
    }

    std::optional<wall*> collision_manager::wall_circle_collided(circle hitbox) {
        for (auto& _wall : obj_manager::get_instance().m_terrain.get_walls()) {
            if (circle::rect_overlap(hitbox, _wall.get_global_hitbox())) return &_wall;
        }

        return std::nullopt;
    }

    bool collision_manager::floor_collided(SDL_FRect hitbox) {
        for (auto& _floor : obj_manager::get_instance().m_terrain.get_floors()) {
            SDL_FRect result;
            SDL_FRect global_hitbox = _floor.get_global_hitbox();

            if (SDL_GetRectIntersectionFloat(&hitbox, &global_hitbox, &result)) {
                if (result.w == 0 || result.h == 0) continue;

                return true;
            }
        }

        return false;
    }

    bool collision_manager::has_wall_trans(vec2 pos) {
        for (auto& _wall : obj_manager::get_instance().m_terrain.get_wall_trans()) {
            if (_wall.get_pos() == pos) return true;
        }

        return false;
    }

    bool collision_manager::has_wall(vec2 pos) {
        for (auto& _wall : obj_manager::get_instance().m_terrain.get_walls()) {
            if (_wall.get_pos() == pos) return true;
        }

        return false;
    }

    bool collision_manager::has_floor(vec2 pos) {
        for (auto& _floor : obj_manager::get_instance().m_terrain.get_floors()) {
            if (_floor.get_pos() == pos) return true;
        }

        return false;
    }

    bool collision_manager::has_wall_line(vec2 src_pos, vec2 dest_pos) {
        for (auto& _wall: obj_manager::get_instance().m_terrain.get_walls()) {
            float x1 = src_pos.x, y1 = src_pos.y, x2 = dest_pos.x, y2 = dest_pos.y;
            SDL_FRect global_hitbox = _wall.get_global_hitbox();

            if (SDL_GetRectAndLineIntersectionFloat(&global_hitbox, &x1, &y1, &x2, &y2)) {
                return true;
            }
        }

        return false;
    }
}
