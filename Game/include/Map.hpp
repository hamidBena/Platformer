#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include "Entity.hpp"
#include "AssetManager.hpp"

#include "JsonLoader.hpp"

class Tile {
public:
    bool isSolid = true;
    sf::FloatRect collider;

    Tile(sf::Vector2f pos, sf::Vector2f size) : collider(pos, size) {}
};

class Map {
private:
    std::vector<Entity> m_mapEntities;      // map objects that have colliders or events like spikes, doors, etc.
    std::vector<Tile> m_colliders;          // the solid blocks on the map
    std::vector<sf::Sprite> m_mapLayers;    // layered textures

public:
    std::vector<Tile>& getColliders() { return m_colliders; }
    void loadFromFile() {
        auto BGTexture = AssetManager::get().loadAsset<sf::Texture>("BG.png");
        auto GroundTexture = AssetManager::get().loadAsset<sf::Texture>("Ground.png");

        m_mapLayers.push_back(sf::Sprite(*BGTexture));
        m_mapLayers.push_back(sf::Sprite(*GroundTexture));

        float scale = 1.5;
        m_mapLayers[1].setScale({scale, scale});
        m_mapLayers[0].setScale({scale, scale});

        const auto& mapData = JsonLoader::get().load("data/Map1.json");
        for (const auto& colBox : mapData) {
            const sf::Vector2f pos = {colBox["x"].get<float>() * scale, colBox["y"].get<float>() * scale};
            const sf::Vector2f size = {colBox["width"].get<float>() * scale, colBox["height"].get<float>() * scale};
            m_colliders.push_back(Tile(pos, size));
        }
    }

    void render(sf::RenderTarget& target) {
        for (const auto& layer : m_mapLayers) {
            target.draw(layer);
        }
        // render colliders for debugging
        for (const auto& tile : m_colliders) {
            sf::RectangleShape rect;
            rect.setPosition(tile.collider.position);
            rect.setSize(tile.collider.size);
            rect.setFillColor(sf::Color(255, 0, 0, 100));
            target.draw(rect);
        }
    }
};