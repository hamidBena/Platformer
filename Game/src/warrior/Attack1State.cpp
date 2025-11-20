// current state
#include "characters/warriorState/Attack1State.hpp"

// transition states
// neutral states
#include "characters/warriorState/IdleState.hpp"

// attack states
#include "characters/warriorState/Attack2State.hpp"

// hit states
#include "characters/warriorState/HitState.hpp"


#include "characters/Warrior.hpp"

void Attack1State::handleInput(Entity& entity) {}

void Attack1State::handleEvent(Entity& entity, const sf::Event& event) {
    if(auto click = event.getIf<sf::Event::MouseButtonPressed>()){
        if(click->button == sf::Mouse::Button::Left){
            nextAttack = true;
            transitionASAP = true;
        }
    }
}

void Attack1State::update(Entity& entity, const float& dt) {
    EntityState::update(entity, dt);

    if(animation.isFinished() && (timer >= 0.5f || transitionASAP)){

        if(entity.isHit) {entity.changeState<HitState>(std::make_unique<HitState>()); return;}
        if(nextAttack) {entity.changeState<Attack2State>(std::make_unique<Attack2State>()); return;}

        entity.changeState<IdleState>(std::make_unique<IdleState>());
        
    }
}