#include "GlueProjectile.hpp"
#include "Bloon.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <thread>
#include <chrono>

void GlueProjectile::flightLoop() {
    // Reuse base flight loop — onHit() below handles the slow effect
    Projectile::flightLoop();
}

void GlueProjectile::onHit(std::shared_ptr<Bloon> target) {
    if (!target) return;

    auto& cfg = GameConfig::instance();
    float factor   = cfg.getFloat("projectiles.glue.slow_factor", 0.5f);
    float baseDur  = cfg.getFloat("projectiles.glue.slow_duration", 3.0f);
    float duration = baseDur * _durationMul;

    if (_splatter && _bloonManager) {
        // Glue Splatter: AoE slow in a large radius (forceSlowable=true for soak)
        _bloonManager->slowAllInRadius(target->getPosition(), _splatterRadius,
                                       factor, duration, _soak);
    } else {
        // Single-bloon slow, optionally bypassing ceramic immunity
        if (_soak || target->isSlowable()) {
            target->slow(factor, duration);
        }
    }

    if (_corrosive && target) {
        // Corrosive: 1 damage every 2 seconds for the slow duration
        std::thread([target, duration]() {
            constexpr float INTERVAL = 2.0f;
            float elapsed = 0.0f;
            while (elapsed + INTERVAL <= duration && target->isAlive()) {
                float speedMul = GameConfig::instance().getSpeedMultiplier();
                if (speedMul < 0.01f) speedMul = 0.01f;
                std::this_thread::sleep_for(std::chrono::milliseconds(
                    static_cast<int>((INTERVAL * 1000.0f) / speedMul)));
                elapsed += INTERVAL;
                if (target->isAlive()) target->takeDamage(1);
            }
        }).detach();
    }
}
