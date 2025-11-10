#pragma once
#include <SFML/Graphics.hpp>

class Entity {
public:
    Entity() {
        m_collider = sf::FloatRect(m_position, sf::Vector2f(50.f, 50.f));
    }
    virtual ~Entity() = default;

    virtual void update(float dt) = 0;
    virtual void handleEvent(const sf::Event& event){}
    virtual void render(sf::RenderTarget& target) = 0;
public:
    sf::Vector2f m_position;
    sf::Vector2f m_velocity;
    sf::Vector2f m_acceleration;
    sf::FloatRect m_collider;
};

