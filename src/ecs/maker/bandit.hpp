#pragma once

#include "entt/entt.hpp"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_stdinc.h"

#include "../component/hitbox.hpp"
#include "../component/entity.hpp"
#include "../component/visible.hpp"
#include "../component/position.hpp"
#include "../component/movement.hpp"

#include "../../core/manager/animation.hpp"

inline void make_bandit(entt::registry& reg, float x, float y) {
    auto entity = reg.create();

    reg.emplace<Position>(entity, x, y);
    reg.emplace<Movement>(entity, 0.f, 0.f, 0.8f, 3.f, 0.4f);
    reg.emplace<WantMove>(entity, 0.f, 0.f);
    reg.emplace<MoveAndCollideWall>(entity, true);

    reg.emplace<Health>(entity, 4, 4, true);
    reg.emplace<RectHitbox>(entity, SDL_FRect{3.f, 3.f, 9.f, 9.f});
    reg.emplace<AIContainer>(entity, AIContainerID::bandit, 30 + SDL_rand(90), 0);

    reg.emplace<Sprite>(entity, 1);
    reg.emplace<Animation>(
        entity, animation_manager::get_instance().get_clip_idx("bandit_idle")
    );

    reg.emplace<WeaponViewer>(entity, "sprBanditGun_0", SDL_FPoint{8.f, 2.f}, SDL_randf() * 360.f);
}