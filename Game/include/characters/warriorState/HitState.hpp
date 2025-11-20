#pragma once

#include "core/EntityState.hpp"
#include "utils/AssetManager.hpp"

class HitState : public EntityState {
    
public:
    void onEnter() override {}
    void onExit() override {}

    void handleInput(Entity& entity) override;
    void handleEvent(Entity& entity, const sf::Event& event) override;
    void update(Entity& entity, const float& dt) override;


    HitState() : EntityState(StateAnimation(AssetManager::get().loadAsset<sf::Texture>("Warrior/Get Hit.png"), 3, false)) {}
    
public:
    bool nextAttack = false;
};