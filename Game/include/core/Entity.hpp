#pragma once
#include <SFML/Graphics.hpp>
#include "Collision.hpp"
#include "EntityState.hpp"

#include <iostream>

class Entity {
public:
    Entity(Collider c, CollisionHandler& handler) : m_position(c.m_collider.position), m_collider(c), m_velocity(0.f, 0.f), m_acceleration(0.f, 0.f){
        m_collider.attachSync([this](const sf::Vector2f& pos) {
            this->m_position = pos;
        });
        m_collider.velocity = &m_velocity;

        handler.addCollider(&m_collider);
    }

    virtual ~Entity() = default;

    virtual void update(float dt) {
        //update the entity state   before the physics stuff, so that the collision handler has set the velocity to 0
        resetState();
        if(m_velocity.y > 0.f) isFalling = true;
        if(m_velocity.y == 0.f) isGrounded = true;
        if(m_velocity.y < 0.f) isJumping = true;

        if(abs(m_velocity.x) >= 10.f) isMoving = true;
        if(m_velocity.x < 0.f) direction = true;
        if(m_velocity.x > 0.f) direction = false;

        if(health <= 0) isDead = true;

        handleInput();
        m_velocity += m_acceleration * dt;
        m_position += m_velocity * dt;

        m_velocity.x -= m_velocity.x * drag * 20 * dt;   //damping
        m_velocity.y -= m_velocity.y * drag * dt;   //damping

        m_acceleration = sf::Vector2f(0.f, gravity);

        if (std::abs(m_velocity.x) < 0.01f) m_velocity.x = 0.f;
        if (std::abs(m_velocity.y) < 0.01f) m_velocity.y = 0.f;

        //sync collider position with the entity's position
        m_collider.m_collider.position = m_position;

        if(m_state) m_state->update(*this, dt);
    }

    virtual void handleEvent(const sf::Event& event) {m_state->handleEvent(*this, event);}
    virtual void handleInput() {m_state->handleInput(*this);}

    virtual void render(sf::RenderTarget& target) {
        m_state->render(target, m_position);
        //m_collider.render(target);
    }

    template <typename T>
    void changeState(std::unique_ptr<T> newState){
        m_state->onExit();
        m_state = std::move(newState);
        m_state->onEnter();
        m_state->update(*this, 0.f);
    }

public:
    sf::Vector2f m_position;
    sf::Vector2f m_velocity;
    sf::Vector2f m_acceleration;
    Collider m_collider;

    bool isGrounded = false;
    bool isFalling = false;
    bool isJumping = false;
    bool isMoving = false;
    bool direction = false; //true for left
    std::unique_ptr<EntityState> m_state;

    const float drag = 0.5f;
    static constexpr float gravity = 300.0f;

    //stats
    float health = 100.f;
    bool isDead = false;
    bool isHit = false;

protected:
    void resetState() {
        isGrounded = false;
        isFalling = false;
        isJumping = false;
        isMoving = false;
        isDead = false;
    }

};

