// current state
#include "characters/warriorState/Attack3State.hpp"

//transition states
#include "characters/warriorState/IdleState.hpp"

// hit states
#include "characters/warriorState/HitState.hpp"

#include "characters/Warrior.hpp"

void Attack3State::handleInput(Entity& entity) {}

void Attack3State::handleEvent(Entity& entity, const sf::Event& event) {}

void Attack3State::update(Entity& entity, const float& dt) {
    EntityState::update(entity, dt);

    if(animation.isFinished() && (timer >= 0.75f || transitionASAP)){
        if(entity.isHit) {entity.changeState<HitState>(std::make_unique<HitState>()); return;}
        if(entity.isGrounded) {entity.changeState<IdleState>(std::make_unique<IdleState>()); return;}
    }
}