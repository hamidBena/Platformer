// current state
#include "characters/warriorState/Attack1State.hpp"

// transition states
#include "characters/warriorState/Attack2State.hpp"
#include "characters/warriorState/IdleState.hpp"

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
        if(nextAttack) entity.changeState<Attack2State>(std::make_unique<Attack2State>());
        else           entity.changeState<IdleState>(std::make_unique<IdleState>()); 
    }
}