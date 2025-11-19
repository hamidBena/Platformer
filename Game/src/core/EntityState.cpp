#include "core/EntityState.hpp"
#include "core/Entity.hpp"

void EntityState::render(sf::RenderTarget& target, sf::Vector2f position){
    sf::Sprite sprite(*AssetManager::get().get<sf::Texture>(animation.textureID));
    sprite.setTextureRect(animation.textureRect);
    sprite.setPosition(position + sf::Vector2f(30.f, 40.f) / 2.f);
    sf::Vector2f origin = animation.frameSize / 2.f;

    sprite.setOrigin(sf::Vector2f(animation.frameSize)/2.f);
    if(animation.mirror) sprite.setScale({-1.f, 1.f});
    target.draw(sprite);
}

void EntityState::update(Entity& entity, const float& dt) { 
    timer += dt; 
    animation.update(dt);
    animation.mirror = entity.direction;
}