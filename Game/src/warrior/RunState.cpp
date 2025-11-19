// current state
#include "characters/warriorState/RunState.hpp"

// transition states
#include "characters/warriorState/Attack1State.hpp"
#include "characters/warriorState/FallState.hpp"
#include "characters/warriorState/JumpState.hpp"
#include "characters/warriorState/IdleState.hpp"

#include "characters/Warrior.hpp"

void RunState::handleInput(Entity& entity) {
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)){
        entity.m_velocity.x = -100.f;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)){
        entity.m_velocity.x = 100.f;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)){
        entity.m_velocity.y = -entity.gravity;
    }
}

void RunState::handleEvent(Entity& entity, const sf::Event& event) {
    if(auto click = event.getIf<sf::Event::MouseButtonPressed>()){
        if(click->button == sf::Mouse::Button::Left){
            entity.changeState<Attack1State>(std::make_unique<Attack1State>());
        }
    }
}

void RunState::update(Entity& entity, const float& dt) {
    EntityState::update(entity, dt);

    if(entity.isFalling) entity.changeState<FallState>(std::make_unique<FallState>());
    if(entity.isJumping) entity.changeState<JumpState>(std::make_unique<JumpState>());
    if(!entity.isMoving) entity.changeState<IdleState>(std::make_unique<IdleState>());
}