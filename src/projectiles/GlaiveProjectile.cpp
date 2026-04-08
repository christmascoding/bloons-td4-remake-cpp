#include "GlaiveProjectile.hpp"
#include "Bloon.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <iostream>
#include <limits>
#include <thread>
#include <unordered_set>

static constexpr float PI = 3.14159265f;

void GlaiveProjectile::loadAnimFrames() {
    if (_assetsLoaded) return;

    const std::string path = getAssetPath();
    _animFrames.resize(1);
    if (!_animFrames[0].loadFromFile(path)) {
        std::cerr << "GlaiveProjectile: failed to load " << path << "\n";
    } else {
        _animFrames[0].setSmooth(true);
    }

    _frameCount = 1;
    _frameHitOffsets.assign(1, sf::Vector2f{0.f, 0.f});
    _frameHitRadii.assign(1, 14.f);

    if (_frameCount > 0)
        _texture = _animFrames[0];

    _assetsLoaded = true;
}

void GlaiveProjectile::flightLoop() {
    using clock = std::chrono::steady_clock;

    auto nearestCandidate = [&](const sf::Vector2f& from, float searchRadius,
                                const std::unordered_set<void*>& alreadyHit) -> std::shared_ptr<Bloon> {
        if (!_bloonManager) {
            return nullptr;
        }

        auto candidates = _bloonManager->getBloonsInRange(from, searchRadius);
        std::shared_ptr<Bloon> best;
        float bestDistSq = std::numeric_limits<float>::max();

        for (auto& b : candidates) {
            if (!b || !b->isAlive())
                continue;
            if (alreadyHit.count(static_cast<void*>(b.get())))
                continue;

            const sf::Vector2f bp = b->getPosition();
            const float dx = bp.x - from.x;
            const float dy = bp.y - from.y;
            const float d2 = dx * dx + dy * dy;
            if (d2 < bestDistSq) {
                bestDistSq = d2;
                best = b;
            }
        }
        return best;
    };

    sf::Vector2f origin;
    sf::Vector2f launchTarget;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        origin = _origin;
        launchTarget = _targetPos;
    }

    std::unordered_set<void*> alreadyHit;
    const int maxChains = std::max(1, getChainHits());
    const float speed = getSpeed();
    const float hitRadius = std::max(10.0f, getHitRadius());
    const float maxTravel = std::max(60.0f, getMaxTravel());
    const float chainSearchRadius = GameConfig::instance().getFloat("projectiles.glaive.chain_search_radius", 170.0f);

    int hits = 0;
    float travelled = 0.0f;
    float spinDeg = 0.0f;
    auto last = clock::now();

    // Start by homing to the intended first target neighborhood.
    sf::Vector2f fallback = launchTarget;
    std::shared_ptr<Bloon> currentTarget = nearestCandidate(launchTarget, chainSearchRadius, alreadyHit);
    if (!currentTarget) {
        currentTarget = nearestCandidate(origin, chainSearchRadius, alreadyHit);
    }

    // Chain-hit phase
    while (!_stopRequested.load() && hits < maxChains && travelled < maxTravel) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - last).count();
        last = now;
        if (dt > 0.05f)
            dt = 0.05f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        sf::Vector2f pos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos = _position;
        }

        if (!currentTarget || !currentTarget->isAlive() || alreadyHit.count(static_cast<void*>(currentTarget.get()))) {
            currentTarget = nearestCandidate(pos, chainSearchRadius, alreadyHit);
            if (!currentTarget) {
                break;
            }
        }

        sf::Vector2f tp = currentTarget->getPosition();
        sf::Vector2f dir = tp - pos;
        float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        spinDeg += 900.0f * dt;

        if (dist <= hitRadius) {
            currentTarget->takeDamage(getDamage(), getLayerPenetration());
            onHit(currentTarget);
            alreadyHit.insert(static_cast<void*>(currentTarget.get()));
            ++hits;
            fallback = tp;
            currentTarget.reset();
        } else if (dist > 0.001f) {
            float stepLen = std::min(speed * dt, dist);
            sf::Vector2f step = (dir / dist) * stepLen;
            travelled += stepLen;
            std::lock_guard<std::mutex> lock(_mutex);
            _position += step;
            _angleDeg = spinDeg;
            _currentFrame = 0;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    // Return phase
    while (!_stopRequested.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - last).count();
        last = now;
        if (dt > 0.05f)
            dt = 0.05f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        sf::Vector2f pos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos = _position;
        }

        sf::Vector2f dir = origin - pos;
        float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        spinDeg += 900.0f * dt;

        if (dist <= 8.0f) {
            break;
        }

        if (dist > 0.001f) {
            float stepLen = std::min(speed * dt, dist);
            sf::Vector2f step = (dir / dist) * stepLen;
            std::lock_guard<std::mutex> lock(_mutex);
            _position += step;
            _angleDeg = spinDeg;
            _currentFrame = 0;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    _finished.store(true);
}
