//current state
#include "characters/warriorState/JumpState.hpp"

// transition states
#include "characters/warriorState/FallState.hpp"
#include "characters/warriorState/IdleState.hpp"
#include "characters/warriorState/Attack1State.hpp"

#include "characters/Warrior.hpp"

void JumpState::handleInput(Entity& entity) {
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)){
        entity.m_velocity.x = -100.f;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)){
        entity.m_velocity.x = 100.f;
    }
}

void JumpState::handleEvent(Entity& entity, const sf::Event& event) {
    if(auto click = event.getIf<sf::Event::MouseButtonPressed>()){
        if(click->button == sf::Mouse::Button::Left){
            entity.changeState<Attack1State>(std::make_unique<Attack1State>());
        }
    }
}

void JumpState::update(Entity& entity, const float& dt) {
    EntityState::update(entity, dt);

    if(entity.isFalling) entity.changeState<FallState>(std::make_unique<FallState>());
    if(entity.isGrounded) entity.changeState<IdleState>(std::make_unique<IdleState>());

}