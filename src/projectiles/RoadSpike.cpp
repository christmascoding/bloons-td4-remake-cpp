#include "RoadSpike.hpp"
#include "BloonManager.hpp"
#include "Bloon.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <iostream>

// ============================================================
//  Placement  (replaces launch() for spikes)
// ============================================================

void RoadSpike::placeAt(sf::Vector2f pathPos, sf::Vector2f spawnPos) {
    _pathPos = pathPos;
    _spawnPos = spawnPos;

    // Start animation at 0 if a spawn origin was given, otherwise skip straight to 1
    bool hasAnim = (spawnPos.x >= 0.f);
    _animProgress.store(hasAnim ? 0.f : 1.f);

    {
        std::lock_guard<std::mutex> lock(_mutex);
        _position = hasAnim ? spawnPos : pathPos;
        _angleDeg = 0.0f;
    }

    _spikeHp.store(getMaxSpikeHp());
    _finished.store(false);
    _stopRequested.store(false);

    _thread = std::thread(&RoadSpike::flightLoop, this);
}

// ============================================================
//  Collision loop  (runs in child thread)
// ============================================================

void RoadSpike::flightLoop() {
    using clock = std::chrono::steady_clock;

    // --- Animation phase: ease-out exponential from spawnPos → pathPos ---
    // animProgress goes 0→1; we use p = 1 - exp(-k * t) which starts fast and
    // decelerates, clamped to 1.0 when close enough.
    constexpr float ANIM_RATE = 6.0f;    // higher = faster overall slide
    constexpr float ANIM_DONE = 0.995f;  // threshold to snap to final position

    auto animStart = clock::now();
    if (_animProgress.load() < 1.f) {
        while (!_stopRequested.load()) {
            float elapsed = std::chrono::duration<float>(clock::now() - animStart).count();
            float p = 1.f - std::exp(-ANIM_RATE * elapsed);
            if (p >= ANIM_DONE) {
                p = 1.f;
            }
            _animProgress.store(p);

            // Update drawn position under lock
            sf::Vector2f drawn = _spawnPos + (_pathPos - _spawnPos) * p;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                _position = drawn;
            }

            if (p >= 1.f)
                break;
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
    }

    // Snap to final resting position
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _position = _pathPos;
    }
    _animProgress.store(1.f);

    // --- Collision detection phase ---
    const float detRadius = getDetectionRadius();
    const int dmg = getDamage();

    while (!_stopRequested.load() && !_finished.load()) {
        if (_spikeHp.load() <= 0) {
            _finished.store(true);
            break;
        }

        sf::Vector2f myPos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            myPos = _position;
        }

        if (_bloonManager) {
            auto target = _bloonManager->getFirstBloonInRange(myPos, detRadius);
            if (target && target->isAlive()) {
                // Drain all spike HP into the bloon until spike is exhausted or bloon dies.
                // This prevents bloons from walking through spikes while alive.
                while (target->isAlive() && _spikeHp.load() > 0) {
                    target->takeDamage(dmg, getLayerPenetration());
                    int remaining = _spikeHp.fetch_sub(1) - 1;
                    if (remaining <= 0) {
                        _finished.store(true);
                        break;
                    }
                }
                if (_finished.load()) break;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    _finished.store(true);
}

// ============================================================
//  Rendering  (main thread)
//  Spikes sit flat on the ground — no rotation.
// ============================================================

void RoadSpike::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || _finished.load())
        return;

    std::lock_guard<std::mutex> lock(_mutex);

    const sf::Texture& tex = _cachedTex ? *_cachedTex : _texture;
    sf::Sprite sprite(tex);

    sf::Vector2u sz = tex.getSize();
    sprite.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
    sprite.setPosition(_position);

    // Scale to a reasonable in-game size, accounting for display scale
    float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);
    float desiredH = 40.0f * displayScale;
    float scale = desiredH / static_cast<float>(sz.y);
    sprite.setScale({scale, scale});

    window.draw(sprite);
}
