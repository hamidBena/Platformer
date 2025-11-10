#pragma once
#include "Entity.hpp"
#include "AssetManager.hpp"
#include "WarriorAnimation.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>

class Warrior : public Entity {
public:
    ~Warrior() override = default;

    void update(float dt) override {
        m_position += m_velocity * dt;
        m_velocity += m_acceleration * dt;
        m_velocity *= 0.99f;

        m_acceleration = sf::Vector2f(10.f, 30.f);

        m_stateMachine.update(dt, m_position);

        if(m_velocity.y > 10.f) m_stateMachine.applyState(warriorStates::Fall);
        else if(m_velocity.y < -10.f) m_stateMachine.applyState(warriorStates::Jump);

        if(abs(m_velocity.x) < 10.f && abs(m_velocity.y) < 10.f) m_stateMachine.applyState(warriorStates::Idle);

        if(m_stateMachine.getCurrentStateEnum() == warriorStates::Idle && abs(m_velocity.x) > 10.f) m_stateMachine.applyState(warriorStates::Run);

        m_collider.position = m_position;

    }

    void handleEvent(const sf::Event& event) override {
        if (event.is<sf::Event::KeyPressed>()) {
            const auto& keyEvent = *event.getIf<sf::Event::KeyPressed>();
            if (keyEvent.code == sf::Keyboard::Key::Space) {
                jump();
            }
        }
    }

    void render(sf::RenderTarget& target) override {
        target.draw(m_stateMachine.getCurrentState()->sprite);
        sf::RectangleShape rect;
        rect.setPosition(m_collider.position);
        rect.setSize(m_collider.size);
        rect.setFillColor(sf::Color(255, 0, 0, 100));
        target.draw(rect);
    }

private:
    void jump() {
        m_velocity.y = -200.f;
        m_stateMachine.applyState(warriorStates::Jump);
    }

    WarriorStateMachine m_stateMachine;

};
