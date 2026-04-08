#include "PlasmaOrb.hpp"
#include "Bloon.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <algorithm>

static constexpr float PI = 3.14159265f;

void PlasmaOrb::flightLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    // Snapshot the target's initial position — orb flies in a straight line
    sf::Vector2f targetPos;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        auto tgt = _target.lock();
        if (tgt && tgt->isAlive()) {
            targetPos = tgt->getPosition();
        } else {
            float rad = _angleDeg * PI / 180.0f;
            targetPos = _position + sf::Vector2f(std::cos(rad), std::sin(rad)) * 500.0f;
        }
    }

    const float speed = getSpeed();
    const float maxTravel = getMaxTravel();
    const int pierce = getPierce();
    float travelled = 0.0f;
    int hitsLeft = pierce;

    _hitBloons.clear();

    while (!_stopRequested.load() && !_finished.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.05f)
            dt = 0.05f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        sf::Vector2f pos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos = _position;
        }

        // --- Collision: hit bloons we haven't already hit ---
        if (_bloonManager) {
            auto nearby = _bloonManager->getFirstBloonInRange(pos, HIT_RADIUS);
            if (nearby && nearby->isAlive()) {
                void* id = static_cast<void*>(nearby.get());
                if (std::find(_hitBloons.begin(), _hitBloons.end(), id) == _hitBloons.end()) {
                    nearby->takeDamage(getDamage(), getLayerPenetration());
                    onHit(nearby);
                    _hitBloons.push_back(id);
                    --hitsLeft;
                    if (hitsLeft <= 0) {
                        _finished.store(true);
                        break;
                    }
                }
            }
        }

        // --- Move straight toward the snapshotted target position ---
        sf::Vector2f dir = targetPos - pos;
        float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        if (dist < 1.0f) {
            // Reached the original target location; keep flying in same direction
            float rad = _angleDeg * PI / 180.0f;
            dir = sf::Vector2f(std::cos(rad), std::sin(rad));
            dist = 1.0f;
        }

        sf::Vector2f step = (dir / dist) * speed * dt;
        float stepLen = std::sqrt(step.x * step.x + step.y * step.y);
        travelled += stepLen;

        {
            std::lock_guard<std::mutex> lock(_mutex);
            _position += step;
            _angleDeg = std::atan2(dir.y, dir.x) * 180.0f / PI;
        }

        if (travelled >= maxTravel) {
            _finished.store(true);
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    _finished.store(true);
}
