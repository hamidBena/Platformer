#pragma once
#include <SFML/Graphics.hpp>
#include "Level.hpp"
#include "utils/AssetManager.hpp"
#include "Collision.hpp"

class Game {
public:
    Game() 
    : m_window(sf::VideoMode({1800, 1200}), "Platformer Game") {
        m_window.setFramerateLimit(60);
        m_level = std::make_unique<Level>();
    }

    void run() {
        sf::Clock clock;

        while (m_window.isOpen()) {
            while (const std::optional event = m_window.pollEvent()) {
                if (event->is<sf::Event::Closed>() ||
                    (event->is<sf::Event::KeyPressed>() &&
                     event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Escape)) {
                    m_window.close();
                }

                m_level->handleEvent(*event);
            }

            float dt = clock.restart().asSeconds();
            m_level->update(dt);

            m_window.clear(sf::Color::Black);
            m_level->render(m_window);
            m_window.display();
        }
    }

private:


private:
    sf::RenderWindow m_window;
    std::unique_ptr<Level> m_level;
};
