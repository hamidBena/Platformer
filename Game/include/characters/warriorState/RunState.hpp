#pragma once

#include "core/EntityState.hpp"
#include "utils/AssetManager.hpp"

class RunState : public EntityState {
    
public:
    void onEnter() override {}
    void onExit() override {}

    void handleInput(Entity& entity) override;
    void handleEvent(Entity& entity, const sf::Event& event) override;
    void update(Entity& entity, const float& dt) override;

    RunState() : EntityState(StateAnimation(AssetManager::get().loadAsset<sf::Texture>("Warrior/Run.png"), 6, true)) {}
};