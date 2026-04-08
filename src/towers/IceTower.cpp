#include "IceTower.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <chrono>

// The Ice Tower has no projectile — it simply pulses a freeze effect on all
// bloons within range whenever the attack cooldown expires AND there is at
// least one bloon in range.

void IceTower::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    while (!_stopRequested.load() && _active.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.1f) dt = 0.1f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        if (!_roundActive.load()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
            lastTime = clock::now();
            continue;
        }

        sf::Vector2f pos;
        { std::lock_guard<std::mutex> lock(_mutex); pos = _position; }

        float range = getEffectiveRange();

        // Only fire if there is at least one bloon in range
        bool hasTarget = false;
        if (_bloonManager)
            hasTarget = (_bloonManager->getFirstBloonInRange(pos, range) != nullptr);

        if (hasTarget) {
            bool shouldFire = false;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                _attackTimer += dt;
                if (_attackTimer >= getAttackSpeed()) {
                    _attackTimer -= getAttackSpeed();
                    shouldFire = true;
                }
            }

            if (shouldFire && _bloonManager) {
                float dur = GameConfig::instance().getFloat("towers.ice_tower.freeze_duration", 2.0f);
                _bloonManager->freezeAllInRadius(pos, range, dur);
            }
        } else {
            std::lock_guard<std::mutex> lock(_mutex);
            _attackTimer = 0.f;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
