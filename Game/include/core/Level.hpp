#pragma once
#include <SFML/Graphics.hpp>
#include "characters/Warrior.hpp"
#include "Entity.hpp"
#include "Map.hpp"

#include "Camera.hpp"

#include "utils/AssetManager.hpp"


class Level {
public:
    Level() : m_map(m_collisionHandler) {
        m_map.loadMap("data/Map2.json");

        m_player = std::make_unique<Warrior>(sf::FloatRect({500,500}, sf::Vector2f(30.f, 40.f)), m_collisionHandler);
        m_camera.bindPosition(m_player->m_position);
    }
    virtual ~Level() = default;

    virtual void update(const float& dt) {
        m_player->update(dt);
        for (auto& entity : m_entities) {
            entity->update(dt);
        }
        m_collisionHandler.update(dt);

        m_camera.update();
    }
    virtual void handleEvent(const sf::Event& event) {
        m_player->handleEvent(event);
        for (auto& entity : m_entities) {
            entity->handleEvent(event);
        }
    }
    virtual void render(sf::RenderTarget& target) {
        target.setView(m_camera.m_view);

        m_map.render(target);

        m_player->render(target);
        for (auto& entity : m_entities) {
            entity->render(target);
        }
    }

protected:
    std::unique_ptr<Entity> m_player;
    std::vector<std::unique_ptr<Entity>> m_entities;    // enemies and stuff that move  (not map related)
    Map m_map;
    CollisionHandler m_collisionHandler;

    Camera m_camera{sf::Vector2f(800.f, 600.f), m_player->m_position};
};