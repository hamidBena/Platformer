#pragma once

#include "core/EntityState.hpp"
#include "utils/AssetManager.hpp"

class DeathState : public EntityState {
    
public:
    void onEnter() override {}
    void onExit() override {}

    void handleInput(Entity& entity) override;
    void handleEvent(Entity& entity, const sf::Event& event) override;
    void update(Entity& entity, const float& dt) override;


    DeathState() : EntityState(StateAnimation(AssetManager::get().loadAsset<sf::Texture>("Warrior/Death.png"), 9, false)) {}
    
public:
    bool nextAttack = false;
};