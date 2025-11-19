#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <unordered_set>
#include <vector>
#include <algorithm>

class Collider {
public:
    sf::FloatRect m_collider;
    sf::Vector2f* velocity;
    bool isSensor = false;
    bool isStatic = false;

    std::function<void(const sf::Vector2f&)> syncOwner;

    std::function<void()> onCollision;
    std::function<void()> onOverlap;
    std::function<void()> onEnter;
    std::function<void()> onExit;

    std::unordered_set<Collider*> currentOverlaps;

    Collider(sf::FloatRect c, sf::Vector2f* v = nullptr) : m_collider(c), velocity(v) {}

    void attachSync(std::function<void(const sf::Vector2f&)> func) {
        syncOwner = func;
    }

    void render(sf::RenderTarget& target, sf::Color color = sf::Color::Red) {
        sf::RectangleShape rect(m_collider.size);
        rect.setPosition(m_collider.position);
        rect.setFillColor(sf::Color::Transparent);
        rect.setOutlineColor(color);
        rect.setOutlineThickness(-1.f);
        target.draw(rect);
    }
};

class CollisionHandler {
public:
    void addCollider(Collider* collider) {
        m_colliders.push_back(collider);
    }

    void removeCollider(Collider* collider) {
        m_colliders.erase(std::remove(m_colliders.begin(), m_colliders.end(), collider), m_colliders.end());
    }

    void update(const float& dt) {
        for (size_t i = 0; i < m_colliders.size(); ++i) {
            for (size_t j = i + 1; j < m_colliders.size(); ++j) {
                resolveCollision(m_colliders[i], m_colliders[j]);
            }
        }

        for (auto& collider : m_colliders)
            if (collider->syncOwner)
                collider->syncOwner(collider->m_collider.position);
    }

private:
    sf::Vector2f resolveCollision(Collider* A, Collider* B) {
        if ((A->isSensor && B->isSensor) || (A->isStatic && B->isStatic))
            return {0.f, 0.f};

        auto inter = A->m_collider.findIntersection(B->m_collider);
        bool overlapping = inter.has_value();

        // --- Enter / Exit / Overlap Events ---
        if (overlapping) {
            if (!A->currentOverlaps.contains(B)) {
                A->currentOverlaps.insert(B);
                if (A->onEnter) A->onEnter();
            }
            if (!B->currentOverlaps.contains(A)) {
                B->currentOverlaps.insert(A);
                if (B->onEnter) B->onEnter();
            }
            if (A->onOverlap) A->onOverlap();
            if (B->onOverlap) B->onOverlap();
        } else {
            if (A->currentOverlaps.erase(B))
                if (A->onExit) A->onExit();
            if (B->currentOverlaps.erase(A))
                if (B->onExit) B->onExit();
        }

        if (!overlapping || A->isSensor || B->isSensor)
            return {0.f, 0.f};

        // --- Collision Resolution ---
        const sf::FloatRect& o = *inter;
        sf::Vector2f centerA = A->m_collider.position + A->m_collider.size * 0.5f;
        sf::Vector2f centerB = B->m_collider.position + B->m_collider.size * 0.5f;
        sf::Vector2f delta = centerA - centerB;
        sf::Vector2f mtv{};

        if (o.size.x < o.size.y)
            mtv.x = (delta.x < 0.f ? -o.size.x : o.size.x);
        else
            mtv.y = (delta.y < 0.f ? -o.size.y : o.size.y);

        if (!A->isStatic && !B->isStatic) {
            A->m_collider.position += mtv * 0.5f;
            B->m_collider.position -= mtv * 0.5f;
        } else if (!A->isStatic)
            A->m_collider.position += mtv;
        else if (!B->isStatic)
            B->m_collider.position -= mtv;

        if (A->onCollision) A->onCollision();
        if (B->onCollision) B->onCollision();

        if (fabs(mtv.y) > 0.f) {
            // Vertical collision
            if (A->velocity) {
                A->velocity->y = 0.f;
            }
            if (B->velocity) {
                B->velocity->y = 0.f;
            }
        }

        if (fabs(mtv.x) > 0.f) {
            // Horizontal collision
            if (A->velocity) {
                A->velocity->x = 0.f;
            }
            if (B->velocity) {
                B->velocity->x = 0.f;
            }
        }

        return mtv;
    }

private:
    std::vector<Collider*> m_colliders;
};
