#include "Bomb.hpp"
#include "Bloon.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <iostream>
#include <cmath>
#include <chrono>

// ============================================================
//  Asset loading — load all 15 frames up front
// ============================================================

void Bomb::loadAssets() {
    if (_assetsLoaded)
        return;

    // Frame 1 also goes into the base _texture so loadAssets calls from the
    // prototype in BombTower::attackLoop() don't crash on getSize() == 0.
    _explosionFrames.resize(15);
    for (int i = 0; i < 15; ++i) {
        std::string path = "assets/Projectiles/Bomb/" + std::to_string(i + 1) + ".png";
        if (!_explosionFrames[i].loadFromFile(path)) {
            std::cerr << "Bomb: failed to load frame: " << path << std::endl;
        } else {
            _explosionFrames[i].setSmooth(true);
        }
    }
    // Point the base-class texture at frame 1 so the prototype draw() works if called
    _texture = _explosionFrames[0];

    _assetsLoaded = true;
}

// ============================================================
//  Draw — frame 1 while flying, frames 2-15 while exploding
// ============================================================

void Bomb::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || _finished.load())
        return;

    const sf::Texture* tex = nullptr;
    int frame = _currentFrame.load();

    if (_exploding.load()) {
        // explosion phase: frame index 1..14 maps to textures [1]..[14]
        if (frame < static_cast<int>(_explosionFrames.size())) {
            tex = &_explosionFrames[frame];
        } else {
            return;  // animation finished, nothing to draw
        }
    } else {
        // in-flight: show the un-exploded bomb (frame 0)
        tex = &_explosionFrames[0];
    }

    std::lock_guard<std::mutex> lock(_mutex);

    sf::Sprite sprite(*tex);
    sf::Vector2u sz = tex->getSize();
    sprite.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
    sprite.setPosition(_position);
    // Bomb sprite points straight; no rotation needed while flying
    if (!_exploding.load()) {
        sprite.setRotation(sf::degrees(_angleDeg + 90.0f));
    }

    float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);
    // In-flight bomb: 45px (slightly larger than a bloon); explosion: 100px
    float desiredH = (_exploding.load() ? 100.0f : 45.0f) * displayScale;
    float scale = desiredH / static_cast<float>(sz.y);
    sprite.setScale({scale, scale});

    window.draw(sprite);
}

// ============================================================
//  Flight loop (child thread)
// ============================================================

void Bomb::flightLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    // Start with launch target position; refreshed every frame for homing behavior.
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

    float speed = getSpeed();
    float maxTravel = getMaxTravel();
    float explRadius = getExplosionRadius();
    float travelled = 0.0f;
    bool allowHit = false;

    // ---- flight phase ----
    while (!_stopRequested.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.05f)
            dt = 0.05f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        // Homing: keep tracking live target position.
        {
            auto tgt = _target.lock();
            if (tgt && tgt->isAlive()) {
                targetPos = tgt->getPosition();
            }
        }

        sf::Vector2f pos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos = _position;
        }

        sf::Vector2f dir = targetPos - pos;
        float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        // Collision — skip first frame so the bomb is rendered at least once
        bool hit = false;
        if (allowHit) {
            if (_bloonManager) {
                auto nearby = _bloonManager->getFirstBloonInRange(pos, HIT_RADIUS);
                hit = (nearby && nearby->isAlive());
            } else if (dist < HIT_RADIUS) {
                auto tgt = _target.lock();
                hit = (tgt && tgt->isAlive());
            }
        }
        allowHit = true;

        if (hit || travelled >= maxTravel) {
            // Always explode at impact/end-of-travel — deals AoE damage
            if (_bloonManager) {
                _bloonManager->damageAllInRadius(pos, explRadius, getDamage(), getLayerPenetration());
            }
            break;  // move on to explosion animation
        }

        // Advance toward target
        if (dist > 0.1f) {
            sf::Vector2f step = (dir / dist) * speed * dt;
            travelled += std::sqrt(step.x * step.x + step.y * step.y);
            std::lock_guard<std::mutex> lock(_mutex);
            _position += step;
            _angleDeg = std::atan2(dir.y, dir.x) * 180.0f / 3.14159265f;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    // ---- explosion animation phase ----
    // Switch draw() to explosion mode; _finished stays false until we're done
    _exploding.store(true);
    _currentFrame.store(1);  // start from frame 2 (index 1) — frame 1 is the un-exploded bomb
    float frameTimer = 0.0f;

    while (!_stopRequested.load() && _currentFrame.load() < static_cast<int>(_explosionFrames.size())) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.05f)
            dt = 0.05f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        frameTimer += dt;
        if (frameTimer >= FRAME_DURATION) {
            _currentFrame.fetch_add(1);
            frameTimer = 0.0f;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    // Only now is the projectile truly done — ProjectileManager can clean it up
    _finished.store(true);
}
