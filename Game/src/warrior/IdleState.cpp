// current state
#include "characters/warriorState/IdleState.hpp"

// transition states

// neutral states
#include "characters/warriorState/RunState.hpp"
#include "characters/warriorState/JumpState.hpp"
#include "characters/warriorState/FallState.hpp"

// hit states
#include "characters/warriorState/HitState.hpp"
#include "characters/warriorState/DeathState.hpp"

// attack states
#include "characters/warriorState/Attack1State.hpp"


#include "characters/Warrior.hpp"

void IdleState::handleInput(Entity& entity) {
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)){
        entity.m_velocity.x -= entity.walkingSpeedDt;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)){
        entity.m_velocity.x += entity.walkingSpeedDt;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::F)){   // just for testing 
        entity.isHit = true;
        entity.health -= 40.f;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)){
        entity.m_velocity.y = -entity.jumpPower;
    }
    if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Right)){
        entity.dash();
    }
}

void IdleState::handleEvent(Entity& entity, const sf::Event& event) {
    if(auto click = event.getIf<sf::Event::MouseButtonPressed>()){
        if(click->button == sf::Mouse::Button::Left){
            entity.changeState<Attack1State>(std::make_unique<Attack1State>());
        }
    }
}

void IdleState::update(Entity& entity, const float& dt) {
    EntityState::update(entity, dt);

    if(entity.isFalling) {entity.changeState<FallState>(std::make_unique<FallState>()); return;}
    if(entity.isHit) {entity.changeState<HitState>(std::make_unique<HitState>()); return;}
    if(entity.isDead) {entity.changeState<DeathState>(std::make_unique<DeathState>()); return;}
    if(entity.isJumping) {entity.changeState<JumpState>(std::make_unique<JumpState>()); return;}
    if(entity.isMoving) {entity.changeState<RunState>(std::make_unique<RunState>()); return;}

}