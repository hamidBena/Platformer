#pragma once

#include "Collision.hpp"
#include "Entity.hpp"
#include "utils/JsonLoader.hpp"
#include "utils/UUID.hpp"
#include "utils/AssetManager.hpp"

#include <SFML/Graphics.hpp>


class Map {
public:
    Map(CollisionHandler& handler) : m_collisionHandler(handler) {}

    void loadMap(const std::string& path){
        const auto& data = JsonLoader::get().load(path);
        m_colliders.reserve(data.size());
        for (auto& collider : data) {
            float x = collider["x"];
            float y = collider["y"];
            float width = collider["width"];
            float height = collider["height"];

            Collider c(sf::FloatRect({x, y}, {width, height}));
            c.isStatic = true;
            m_colliders.emplace_back(c);
            m_collisionHandler.addCollider(&m_colliders.back());
        }

        m_groundTexture = AssetManager::get().loadAsset<sf::Texture>("ground.png");
        m_BGTexture = AssetManager::get().loadAsset<sf::Texture>("BG.png");
    }

    void render(sf::RenderTarget& target){
        static const float tileSize = 16.f;
        sf::Sprite ground(*AssetManager::get().get<sf::Texture>(m_groundTexture));
        sf::Sprite BG(*AssetManager::get().get<sf::Texture>(m_BGTexture));

        BG.move({-tileSize, tileSize * 7});
        ground.move({tileSize * 0, tileSize * 0});
        static const float scale = 1.25;
        ground.setScale({scale, scale});

        target.draw(BG);
        target.draw(ground);
        //for(auto& collider : m_colliders){
        //    collider.render(target);
        //}
    }

private:
    CollisionHandler& m_collisionHandler;
    std::vector<Collider> m_colliders;

    core::UUID m_groundTexture;
    core::UUID m_BGTexture;

};