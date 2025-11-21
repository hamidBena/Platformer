//current state
#include "characters/warriorState/FallState.hpp"

// transition states
// neutral states
#include "characters/warriorState/IdleState.hpp"

// attack states
#include "characters/warriorState/Attack1State.hpp"

// hit states
#include "characters/warriorState/HitState.hpp"

#include "characters/Warrior.hpp"

void FallState::handleInput(Entity& entity) {
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)){
        entity.m_velocity.x -= entity.walkingSpeedDt;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)){
        entity.m_velocity.x += entity.walkingSpeedDt;
    }
    if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Right)){
        entity.dash();
    }
}

void FallState::handleEvent(Entity& entity, const sf::Event& event) {
    if(auto click = event.getIf<sf::Event::MouseButtonPressed>()){
        if(click->button == sf::Mouse::Button::Left){
            entity.changeState<Attack1State>(std::make_unique<Attack1State>());
        }
    }
}

void FallState::update(Entity& entity, const float& dt) {
    EntityState::update(entity, dt);

    if(entity.isHit) {entity.changeState<HitState>(std::make_unique<HitState>()); return;}
    if(entity.isGrounded) {entity.changeState<IdleState>(std::make_unique<IdleState>()); return;}

}