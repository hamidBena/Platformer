#pragma once
#include "core/Entity.hpp"
#include "utils/AssetManager.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>

#include "characters/warriorState/IdleState.hpp"

class Warrior : public Entity {
public:
    Warrior(Collider c, CollisionHandler& handler) : Entity(c, handler) {
        m_state = std::make_unique<IdleState>();
    }
    ~Warrior() override = default;
};
