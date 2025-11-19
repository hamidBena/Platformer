#pragma once

#include "core/EntityState.hpp"
#include "utils/AssetManager.hpp"

class Attack3State : public EntityState {
    
public:
    void onEnter() override {}
    void onExit() override {}

    void handleInput(Entity& entity) override;
    void handleEvent(Entity& entity, const sf::Event& event) override;
    void update(Entity& entity, const float& dt) override;


    Attack3State() : EntityState(StateAnimation(AssetManager::get().loadAsset<sf::Texture>("Warrior/Attack3.png"), 5, false)) {}
    
public:
    bool nextAttack = false;
};