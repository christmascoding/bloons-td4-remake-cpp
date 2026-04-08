#include "Whirlwind.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <cmath>
#include <chrono>
#include <unordered_set>

Whirlwind::Whirlwind(bool isTempest) : _isTempest(isTempest) {}

void Whirlwind::flightLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    // Fly in a straight line along the launch angle — ignores target movement
    float angleDeg;
    sf::Vector2f startPos;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        angleDeg = _angleDeg;
        startPos = _position;
    }

    const float rad = angleDeg * 3.14159265f / 180.0f;
    const sf::Vector2f flyDir{std::cos(rad), std::sin(rad)};

    const float speed = getSpeed();
    const float maxTravel = getMaxTravel();
    const float hitRadius = getHitRadius();
    const float pushDist = getPushDistance();
    const int maxBloons = getMaxBloons();
    const bool tempest = _isTempest;

    float travelled = 0.0f;
    int bloonsPushed = 0;
    std::unordered_set<void*> alreadyHit;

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

        // Apply effects to bloons in hit radius
        if (_bloonManager && bloonsPushed < maxBloons) {
            auto nearby = _bloonManager->getBloonsInRange(pos, hitRadius);
            for (auto& bloon : nearby) {
                if (bloonsPushed >= maxBloons)
                    break;
                if (!bloon || !bloon->isAlive())
                    continue;
                void* id = static_cast<void*>(bloon.get());
                if (alreadyHit.count(id))
                    continue;

                alreadyHit.insert(id);
                bloon->pushBack(pushDist);
                bloon->clearFreeze();  // always thaw
                if (!tempest)
                    bloon->clearSlow();  // only regular removes glue
                if (tempest)
                    bloon->takeDamage(1);  // Tempest Tornado deals damage
                ++bloonsPushed;
            }
        }

        // Move forward
        sf::Vector2f step = flyDir * speed * dt;
        float stepLen = std::sqrt(step.x * step.x + step.y * step.y);
        travelled += stepLen;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _position += step;
        }

        if (travelled >= maxTravel) {
            _finished.store(true);
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    _finished.store(true);
}
