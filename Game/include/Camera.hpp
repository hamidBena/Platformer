#pragma once
#include <SFML/Graphics.hpp>


class Camera {
public:
    sf::View m_view;
    sf::Vector2f* m_position;
    sf::Vector2f m_size;

    Camera(const sf::Vector2f& size, sf::Vector2f& position)
        : m_size(size) {
        m_view.setSize(size);
        m_view.setCenter(sf::Vector2f(size.x / 2.0f, size.y / 2.0f));
        bindPosition(position);
    }

    void bindPosition(sf::Vector2f& position) {
        m_position = &position;
    }

    void update() {
        m_view.setCenter(*m_position);
    }
};