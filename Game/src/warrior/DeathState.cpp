// current state
#include "characters/warriorState/DeathState.hpp"

//transition states


#include "characters/Warrior.hpp"

void DeathState::handleInput(Entity& entity) {}

void DeathState::handleEvent(Entity& entity, const sf::Event& event) {}

void DeathState::update(Entity& entity, const float& dt) {
    EntityState::update(entity, dt);
}