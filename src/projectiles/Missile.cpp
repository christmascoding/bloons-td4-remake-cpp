#include "Missile.hpp"
#include "Bloon.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <iostream>

// ============================================================
//  Asset loading
// ============================================================

void Missile::loadAssets() {
    if (_assetsLoaded) return;

    std::string path = getAssetPath();
    if (!_texture.loadFromFile(path))
        std::cerr << "Missile: failed to load: " << path << "\n";
    else
        _texture.setSmooth(true);

    // Load bomb explosion frames (reuse)
    _explosionFrames.resize(15);
    for (int i = 0; i < 15; ++i) {
        std::string p = "assets/Projectiles/Bomb/" + std::to_string(i + 1) + ".png";
        if (!_explosionFrames[i].loadFromFile(p))
            std::cerr << "Missile: failed to load explosion frame: " << p << "\n";
        else
            _explosionFrames[i].setSmooth(true);
    }

    _assetsLoaded = true;
}

// ============================================================
//  Draw
// ============================================================

void Missile::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || _finished.load()) return;

    float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);

    if (_exploding.load()) {
        int frame = _currentFrame.load();
        if (frame >= static_cast<int>(_explosionFrames.size())) return;
        std::lock_guard<std::mutex> lock(_mutex);
        sf::Sprite spr(_explosionFrames[frame]);
        sf::Vector2u sz = _explosionFrames[frame].getSize();
        spr.setOrigin({sz.x / 2.f, sz.y / 2.f});
        spr.setPosition(_position);
        float desiredH = 100.f * displayScale;
        spr.setScale({desiredH / sz.y, desiredH / sz.y});
        window.draw(spr);
    } else {
        std::lock_guard<std::mutex> lock(_mutex);
        sf::Sprite spr(_texture);
        sf::Vector2u sz = _texture.getSize();
        spr.setOrigin({sz.x / 2.f, sz.y / 2.f});
        spr.setPosition(_position);
        spr.setRotation(sf::degrees(_angleDeg + 90.f));
        float desiredH = getDrawSize() * displayScale;
        spr.setScale({desiredH / sz.y, desiredH / sz.y});
        window.draw(spr);
    }
}

// ============================================================
//  Flight loop — homing flight → AoE explosion → animation
// ============================================================

void Missile::flightLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    // Snapshot initial target position for angle; update each tick (homing)
    sf::Vector2f targetPos;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        auto tgt = _target.lock();
        if (tgt && tgt->isAlive())
            targetPos = tgt->getPosition();
        else {
            float rad = _angleDeg * 3.14159265f / 180.f;
            targetPos = _position + sf::Vector2f(std::cos(rad), std::sin(rad)) * 500.f;
        }
    }

    const float speed      = getSpeed();
    const float maxTravel  = getMaxTravel();
    const float explRadius = getExplosionRadius();
    float travelled = 0.f;
    bool  allowHit  = false;

    // ---- flight phase ----
    while (!_stopRequested.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.05f) dt = 0.05f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        // Homing: update target position each tick
        {
            auto tgt = _target.lock();
            if (tgt && tgt->isAlive())
                targetPos = tgt->getPosition();
        }

        sf::Vector2f pos;
        { std::lock_guard<std::mutex> lock(_mutex); pos = _position; }

        sf::Vector2f dir  = targetPos - pos;
        float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        // Collision / proximity check (skip first tick so rocket is visible)
        if (allowHit && (dist < HIT_DIST || travelled >= maxTravel)) {
            if (_bloonManager)
                _bloonManager->damageAllInRadius(pos, explRadius, getDamage() * getAoeDamageMultiplier(), getLayerPenetration());
            onExplosion(pos);
            break;
        }
        allowHit = true;

        if (dist > 0.1f) {
            float step = std::min(speed * dt, dist);
            sf::Vector2f mv = (dir / dist) * step;
            travelled += step;
            std::lock_guard<std::mutex> lock(_mutex);
            _position += mv;
            _angleDeg = std::atan2(dir.y, dir.x) * 180.f / 3.14159265f;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    // ---- explosion animation ----
    _exploding.store(true);
    _currentFrame.store(0);
    float frameTimer = 0.f;

    while (!_stopRequested.load() &&
           _currentFrame.load() < static_cast<int>(_explosionFrames.size())) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.05f) dt = 0.05f;
        dt *= GameConfig::instance().getSpeedMultiplier();
        frameTimer += dt;
        if (frameTimer >= FRAME_DURATION) {
            _currentFrame.fetch_add(1);
            frameTimer = 0.f;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    _finished.store(true);
}
