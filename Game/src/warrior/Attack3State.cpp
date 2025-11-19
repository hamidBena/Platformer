// current state
#include "characters/warriorState/Attack3State.hpp"

//transition states
#include "characters/warriorState/IdleState.hpp"

#include "characters/Warrior.hpp"

void Attack3State::handleInput(Entity& entity) {}

void Attack3State::handleEvent(Entity& entity, const sf::Event& event) {}

void Attack3State::update(Entity& entity, const float& dt) {
    EntityState::update(entity, dt);

    if(animation.isFinished() && (timer >= 0.75f || transitionASAP)){
        entity.changeState<IdleState>(std::make_unique<IdleState>());
    }
}