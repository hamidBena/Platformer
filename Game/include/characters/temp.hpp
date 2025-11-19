#pragma once

#include <SFML/Graphics.hpp>
#include "AssetManager.hpp"
#include <queue>

enum class warriorStates {
    Idle,
    Run,
    Jump,
    Fall,
    GetHit,
    Die,
    Attack1,
    Attack2,
    Attack3
};

class State {
public:
    // properties
    size_t priority = 0;
    bool loop = true;
    float speed = 1.f;

    // metadata
    size_t currentFrame = 0;
    size_t totalFrames;
    sf::Vector2i frameSize = sf::Vector2i(135, 135); // default frame size
    float elapsedTime = 0.f;

    // graphics
    sf::Sprite sprite;
    sf::IntRect textureRect;
    std::shared_ptr<sf::Texture> texture;

    State(std::shared_ptr<sf::Texture> texture, size_t totalFrames = 2, size_t prio = 0, bool loop = true,float speed = 0.1f) : priority(prio), loop(loop), 
    speed(speed), sprite(*texture), totalFrames(totalFrames), texture(texture),
    textureRect(sf::Vector2i(0, 0), frameSize) {
        sprite.setTextureRect(textureRect);
    }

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
            sprite.setTextureRect(textureRect);
        }
    }

    void reset() {
        currentFrame = 0;
        elapsedTime = 0.f;
        textureRect.position = sf::Vector2i(0, 0);
        sprite.setTextureRect(textureRect);
    }

    bool isFinished() const {
        return !loop && currentFrame >= totalFrames-1;
    }
};

class WarriorStateMachine {
private:
    std::string folderName = "Warrior/";

    State Idle =    State(AssetManager::get().loadAsset<sf::Texture>(folderName + "Idle.png")   ,10, 0, true);
    State Jump =    State(AssetManager::get().loadAsset<sf::Texture>(folderName + "Jump.png")   , 2, 0, true);
    State Fall =    State(AssetManager::get().loadAsset<sf::Texture>(folderName + "Fall.png")   , 2, 0, true);
    State Run =     State(AssetManager::get().loadAsset<sf::Texture>(folderName + "Run.png")    , 6, 0, true);
    State GetHit =  State(AssetManager::get().loadAsset<sf::Texture>(folderName + "Get Hit.png"), 3, 2, false);
    State Die =     State(AssetManager::get().loadAsset<sf::Texture>(folderName + "Death.png")  , 9, 3, false);

    State Attack1 = State(AssetManager::get().loadAsset<sf::Texture>(folderName + "Attack1.png"), 4, 1, false);
    State Attack2 = State(AssetManager::get().loadAsset<sf::Texture>(folderName + "Attack2.png"), 4, 1, false);
    State Attack3 = State(AssetManager::get().loadAsset<sf::Texture>(folderName + "Attack3.png"), 5, 1, false);

    State* currentState = &Idle;
    warriorStates currentStateEnum = warriorStates::Idle;

    std::queue<warriorStates> stateQueue;

    void switchState(warriorStates state) {
        currentState->reset();
        switch (state) {
            case warriorStates::Idle:
                currentState = &Idle;
                currentStateEnum = warriorStates::Idle;
                break;
            case warriorStates::Run:
                currentState = &Run;
                currentStateEnum = warriorStates::Run;
                break;
            case warriorStates::Jump:
                currentState = &Jump;
                currentStateEnum = warriorStates::Jump;
                break;
            case warriorStates::Fall:
                currentState = &Fall;
                currentStateEnum = warriorStates::Fall;
                break;
            case warriorStates::GetHit:
                currentState = &GetHit;
                currentStateEnum = warriorStates::GetHit;
                break;
            case warriorStates::Die:
                currentState = &Die;
                currentStateEnum = warriorStates::Die;
                break;
            case warriorStates::Attack1:
                currentState = &Attack1;
                currentStateEnum = warriorStates::Attack1;
                break;
            case warriorStates::Attack2:
                currentState = &Attack2;
                currentStateEnum = warriorStates::Attack2;
                break;
            case warriorStates::Attack3:
                currentState = &Attack3;
                currentStateEnum = warriorStates::Attack3;
                break;
        }
    }
  public:  
    bool applyState(warriorStates state) {
        if(state == currentStateEnum) return true;
        if(currentState->priority <= getState(state)->priority || currentState->isFinished()){
            switchState(state);
            return true;
        }
        return false;
    }

    
public:
    void update(const float& dt, sf::Vector2f position) {
        currentState->update(dt);
        currentState->sprite.setPosition(position);
        
        if (!stateQueue.empty()) {
            if(applyState(stateQueue.front())) 
                stateQueue.pop();
        }
    }

    void queueState(warriorStates state) {
        stateQueue.push(state);
    }
    

    State* getCurrentState() {
        return currentState;
    }

    warriorStates getCurrentStateEnum() {
        return currentStateEnum;
    }

    State* getState(warriorStates state) {
        switch (state) {
            case warriorStates::Idle:
                return &Idle;
            case warriorStates::Run:
                return &Run;
            case warriorStates::Jump:
                return &Jump;
            case warriorStates::Fall:
                return &Fall;
            case warriorStates::GetHit:
                return &GetHit;
            case warriorStates::Die:
                return &Die;
            case warriorStates::Attack1:
                return &Attack1;
            case warriorStates::Attack2:
                return &Attack2;
            case warriorStates::Attack3:
                return &Attack3;
            default:
                return nullptr;
        }
    }

};

