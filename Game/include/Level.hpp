#pragma once
#include <SFML/Graphics.hpp>
#include "Warrior/Warrior.hpp"
#include "Entity.hpp"
#include "Map.hpp"
#include "Camera.hpp"

#include "AssetManager.hpp"


class Level {
public:
    Level() {
        loadLevel();
    }
    virtual ~Level() = default;

    virtual void update(const float& dt) {
        m_player.update(dt);
        for (auto& entity : m_entities) {
            entity->update(dt);
        }
        m_camera.update();
    }
    virtual void handleEvents(const sf::Event& event) {
        m_player.handleEvent(event);
        for (auto& entity : m_entities) {
            entity->handleEvent(event);
        }
    }
    virtual void render(sf::RenderTarget& target) {
        target.setView(m_camera.m_view);

        m_map.render(target);
        m_player.render(target);
        for (auto& entity : m_entities) {
            entity->render(target);
        }
    }
private:
    void Collision() {
        for(auto& col : m_map.getColliders()){
            if(auto intersection = m_player.m_collider.findIntersection(col.collider)) {
                if(intersection->size.x > 0 && intersection->size.y > 0){
                    m_player.m_velocity = sf::Vector2f(0.f, 0.f);
                }
            }
        }
    }

protected:
    virtual void loadLevel(){
        m_map.loadFromFile();
        m_player.m_position = sf::Vector2f(300.f, 600.f);
    }

protected:
    Warrior m_player;
    std::vector<std::unique_ptr<Entity>> m_entities;    // enemies and stuff that move  (not map related)

    Map m_map;
    Camera m_camera{sf::Vector2f(600.f, 400.f), m_player.m_position};

};