#pragma once
#include <SFML/Graphics.hpp>
#include "utils/UUID.hpp"
#include "utils/AssetManager.hpp"

class Entity;

class StateAnimation {
public:
    StateAnimation(core::UUID tID, size_t totalFrames, bool isLoop = false, float speed = 1) : 
                    textureID(tID), totalFrames(totalFrames), loop(isLoop), speed(0.1/speed),
                    textureRect(sf::Vector2i(0, 0), sf::Vector2i(frameSize)) {}


    void update(const float& dt) {
        if (isFinished()) return;
        
        elapsedTime += dt;
        if (elapsedTime >= speed) {
            elapsedTime = 0.f;
            currentFrame++;
            
            if(currentFrame >= totalFrames) {
                currentFrame = loop ? 0 : totalFrames - 1;
            }

            textureRect.position = sf::Vector2i(currentFrame * frameSize.x, 0);
        }
    }

public:
    bool isFinished() const {
        return !loop && currentFrame >= totalFrames-1;
    }

    void reset() {
        currentFrame = 0;
        elapsedTime = 0.f;
        textureRect.position = sf::Vector2i(0, 0);
    }

public:
    // properties
    bool loop = true;
    bool mirror = false;
    float speed = 1.f;

    // metadata
    size_t currentFrame = 0;
    size_t totalFrames;
    sf::Vector2f frameSize = sf::Vector2f(135, 135); // default frame size
    float elapsedTime = 0.f;

    // graphics
    sf::IntRect textureRect;
    core::UUID textureID;
};

class EntityState {
public:
    virtual void onEnter() = 0;
    virtual void onExit() = 0;

    virtual void render(sf::RenderTarget& target, sf::Vector2f position);

    EntityState(StateAnimation anim) : animation(anim) {}
    virtual ~EntityState() {}


    virtual void update(Entity& entity, const float& dt);
    virtual void handleInput(Entity& entity) = 0;
    virtual void handleEvent(Entity& entity, const sf::Event& event) = 0;

public:
    float timer = 0;
    bool transitionASAP = false;
    StateAnimation animation;
};