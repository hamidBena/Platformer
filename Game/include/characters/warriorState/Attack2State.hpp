#pragma once

#include "core/EntityState.hpp"
#include "utils/AssetManager.hpp"

class Attack2State : public EntityState {
    
public:
    void onEnter() override {}
    void onExit() override {}

    void handleInput(Entity& entity) override;
    void handleEvent(Entity& entity, const sf::Event& event) override;
    void update(Entity& entity, const float& dt) override;


    Attack2State() : EntityState(StateAnimation(AssetManager::get().loadAsset<sf::Texture>("Warrior/Attack2.png"), 4, false)) {}
    
public:
    bool nextAttack = false;
};