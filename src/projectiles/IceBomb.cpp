#include "IceBomb.hpp"
#include "Bloon.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <iostream>
#include <cmath>
#include <chrono>

// ============================================================
//  Asset loading — 11 IceBomb frames
// ============================================================

void IceBomb::loadAssets() {
    if (_assetsLoaded)
        return;

    _frames.resize(11);
    for (int i = 0; i < 11; ++i) {
        std::string path = "assets/Projectiles/IceBomb/" + std::to_string(i + 1) + ".png";
        if (!_frames[i].loadFromFile(path)) {
            std::cerr << "IceBomb: failed to load frame: " << path << std::endl;
        } else {
            _frames[i].setSmooth(true);
        }
    }
    _texture = _frames[0];  // base class texture = frame 1 (in-flight)
    _assetsLoaded = true;
}

// ============================================================
//  Draw — frame 1 in-flight, frames 2-11 for explosion
// ============================================================

void IceBomb::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || _finished.load())
        return;

    const sf::Texture* tex = nullptr;
    int frame = _currentFrame.load();

    if (_exploding.load()) {
        if (frame < static_cast<int>(_frames.size())) {
            tex = &_frames[frame];
        } else {
            return;
        }
    } else {
        tex = &_frames[0];
    }

    std::lock_guard<std::mutex> lock(_mutex);

    sf::Sprite sprite(*tex);
    sf::Vector2u sz = tex->getSize();
    sprite.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
    sprite.setPosition(_position);
    if (!_exploding.load()) {
        sprite.setRotation(sf::degrees(_angleDeg + 90.0f));
    }

    float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);
    float desiredH = (_exploding.load() ? 100.0f : 45.0f) * displayScale;
    float scale = desiredH / static_cast<float>(sz.y);
    sprite.setScale({scale, scale});

    window.draw(sprite);
}

// ============================================================
//  Flight loop (child thread)
// ============================================================

void IceBomb::flightLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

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

        sf::Vector2f pos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos = _position;
        }

        sf::Vector2f dir = targetPos - pos;
        float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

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
            if (_bloonManager) {
                _bloonManager->freezeAllInRadius(pos, getFreezeRadius(), getFreezeDuration());
            }
            break;
        }

        if (dist > 0.1f) {
            sf::Vector2f step = (dir / dist) * speed * dt;
            travelled += std::sqrt(step.x * step.x + step.y * step.y);
            std::lock_guard<std::mutex> lock(_mutex);
            _position += step;
            _angleDeg = std::atan2(dir.y, dir.x) * 180.0f / 3.14159265f;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    // ---- explosion animation ----
    _exploding.store(true);
    _currentFrame.store(1);
    float frameTimer = 0.0f;

    while (!_stopRequested.load() && _currentFrame.load() < static_cast<int>(_frames.size())) {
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

    _finished.store(true);
}
