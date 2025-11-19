#pragma once

#include "core/EntityState.hpp"
#include "utils/AssetManager.hpp"

class FallState : public EntityState {
    
public:
    void onEnter() override {}
    void onExit() override {}

    void handleInput(Entity& entity) override;
    void handleEvent(Entity& entity, const sf::Event& event) override;
    void update(Entity& entity, const float& dt) override;

    FallState() : EntityState(StateAnimation(AssetManager::get().loadAsset<sf::Texture>("Warrior/Fall.png"), 2, true)) {}
};