// current state
#include "characters/warriorState/HitState.hpp"

//transition states
// neutral states
#include "characters/warriorState/IdleState.hpp"

// hit states
#include "characters/warriorState/DeathState.hpp"

#include "characters/Warrior.hpp"

void HitState::handleInput(Entity& entity) {}

void HitState::handleEvent(Entity& entity, const sf::Event& event) {}

void HitState::update(Entity& entity, const float& dt) {
    EntityState::update(entity, dt);
    entity.isHit = false;
    if(animation.isFinished() && (timer >= 0.4f || transitionASAP)){

        if(entity.isDead) {entity.changeState<DeathState>(std::make_unique<DeathState>()); return;}
        
        entity.changeState<IdleState>(std::make_unique<IdleState>());

    }
}