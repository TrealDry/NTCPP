#pragma once

#include <vector>
#include <cstdint>
#include <algorithm>
#include <iostream>

#include "../game.hpp"
#include "texture_manager.hpp"

#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_surface.h"

constexpr int c_z_layer_max    = 16 + 1;  // -8 до 8
constexpr int c_z_layer_bottom = -8;
constexpr int c_z_layer_top    = 8;

constexpr int c_window_width  = 320;
constexpr int c_window_height = 240;

namespace ntcpp {
    struct render_request {
        SDL_FRect src_rect;
        SDL_FRect dst_rect;
        SDL_FPoint origin;
        SDL_FlipMode flip;
        float angle_deg;
        uint16_t texture_id;
        char z_layer;
    };

    inline bool is_beyond_screen(const SDL_FRect& dst_rect) {
        return (dst_rect.x + dst_rect.w <= 0.0f) ||
               (dst_rect.x >= static_cast<float>(c_window_width)) ||
               (dst_rect.y + dst_rect.h <= 0.0f) ||
               (dst_rect.y >= static_cast<float>(c_window_height));
    }

    class render_manager {
    public:
        static render_manager& get_instance() {
            static render_manager instance;
            return instance;
        }

        render_manager(render_manager const&) = delete;
        void operator=(render_manager const&) = delete;

        inline void push(render_request req) {
            if (req.z_layer > c_z_layer_top || req.z_layer < c_z_layer_bottom) return;
            if (is_beyond_screen(req.dst_rect)) return;

            queue[req.z_layer + c_z_layer_top].emplace_back(req); 
        }

        void render() {
            SDL_Renderer* _render = ntcpp::game::get_instance().m_renderer;

            for (auto& layer: queue) {
                for (const auto& req: layer) {
                    // есть возможность получить мусор!!!
                    auto* texture = ntcpp::texture_manager::get_instance().get_texture(req.texture_id);

                    SDL_RenderTextureRotated(
                        _render, texture, &req.src_rect,
                        &req.dst_rect, req.angle_deg, &req.origin, req.flip
                    );
                }

                layer.clear();
            }
        }

    private:
        std::vector<render_request> queue[c_z_layer_max];

    private:
        render_manager() {}
    };
};
