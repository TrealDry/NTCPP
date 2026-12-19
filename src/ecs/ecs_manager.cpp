#include "ecs_manager.hpp"

#include "system/animation.hpp"
#include "system/just_move.hpp"
#include "system/projectile.hpp"
#include "system/health_dead.hpp"
#include "system/ai_container.hpp"
#include "system/velocity_calc.hpp"
#include "system/sprite_render.hpp"
#include "system/hitbox_render.hpp"
#include "system/move_and_collide_wall.hpp"

#include "maker/bandit.hpp"

void ecs_manager::init() {
    // update
    m_update_systems.push_back(std::make_unique<ai_container_system>());

    // TODO проверить как в гейммейкере происходит приоритет движения. потому что вроде сначала выставляется скорость, потом она двигается
    m_update_systems.push_back(std::make_unique<velocity_calc_system>());
    m_update_systems.push_back(std::make_unique<just_move_system>());
    m_update_systems.push_back(std::make_unique<move_and_collide_wall_system>());

    m_update_systems.push_back(std::make_unique<projectile_system>());
    m_update_systems.push_back(std::make_unique<health_dead_system>());
    m_update_systems.push_back(std::make_unique<animation_system>());

    // draw
    m_draw_systems.push_back(std::make_unique<sprite_render_system>());
    m_draw_systems.push_back(std::make_unique<hitbox_render_system>());

    make_bandit(m_registry, 16.f, 16.f);
    // auto test_entity = m_registry.create();
    // m_registry.emplace<Position>(test_entity, 0.f, 0.f);
    // m_registry.emplace<RectHitbox>(test_entity, SDL_FRect{0.f, 0.f, 0.f, 0.f});
}

void ecs_manager::update() {
    for (auto& sys : m_update_systems)
        sys.get()->update(m_registry);
}

void ecs_manager::draw() {
    for (auto& sys : m_draw_systems)
        sys.get()->update(m_registry);
}
