#include "Fireball.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <cmath>
#include <chrono>
#include <algorithm>

void Fireball::flightLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    // Snapshot target position at launch — flies straight, no homing
    sf::Vector2f targetPos;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        auto tgt = _target.lock();
        if (tgt && tgt->isAlive()) {
            targetPos = tgt->getPosition();
        } else {
            float rad = _angleDeg * 3.14159265f / 180.0f;
            targetPos = _position + sf::Vector2f(std::cos(rad), std::sin(rad)) * 500.0f;
        }
    }

    const float speed = getSpeed();
    const float maxTravel = getMaxTravel();
    const float explRadius = getExplosionRadius();
    const int maxPierce = getMaxPierce();
    const float HIT_RADIUS = 10.0f;
    float travelled = 0.0f;
    bool allowHit = false;

    while (!_stopRequested.load()) {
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

        sf::Vector2f dir = targetPos - pos;
        float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        // Check for impact
        bool hit = false;
        if (allowHit && _bloonManager) {
            auto nearby = _bloonManager->getFirstBloonInRange(pos, HIT_RADIUS);
            hit = (nearby && nearby->isAlive());
        }
        allowHit = true;

        if (hit || travelled >= maxTravel) {
            // AoE: damage up to maxPierce bloons in explosion radius
            if (_bloonManager) {
                auto bloons = _bloonManager->getBloonsInRange(pos, explRadius);
                int count = 0;
                for (auto& b : bloons) {
                    if (count >= maxPierce)
                        break;
                    if (b && b->isAlive()) {
                        b->takeDamage(getDamage(), getLayerPenetration());
                        ++count;
                    }
                }
            }
            break;
        }

        // Advance toward target
        if (dist > 0.1f) {
            sf::Vector2f step = (dir / dist) * speed * dt;
            float stepLen = std::sqrt(step.x * step.x + step.y * step.y);
            travelled += stepLen;
            std::lock_guard<std::mutex> lock(_mutex);
            _position += step;
            _angleDeg = std::atan2(dir.y, dir.x) * 180.0f / 3.14159265f;
        } else {
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    _finished.store(true);
}
