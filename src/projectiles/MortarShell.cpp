#include "MortarShell.hpp"
#include "Bloon.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <iostream>
#include <cmath>
#include <chrono>
#include <random>

// ============================================================
//  Custom launch — fixed world position, no bloon target
// ============================================================

void MortarShell::launchAt(sf::Vector2f from, sf::Vector2f targetPos) {
    // Apply random positional spread
    if (_spread > 0.f) {
        static thread_local std::mt19937 rng(std::random_device{}());
        std::uniform_real_distribution<float> dist(-_spread, _spread);
        targetPos.x += dist(rng);
        targetPos.y += dist(rng);
    }
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _position = from;
        _fixedTarget = targetPos;
        sf::Vector2f dir = targetPos - from;
        _angleDeg = std::atan2(dir.y, dir.x) * 180.0f / 3.14159265f;
    }
    _finished.store(false);
    _stopRequested.store(false);
    _exploding.store(false);
    _currentFrame.store(0);
    _thread = std::thread([this] { flightLoop(); });
}

// ============================================================
//  Asset loading — 15 MortarHit explosion frames
// ============================================================

void MortarShell::loadAssets() {
    if (_assetsLoaded)
        return;

    _hitFrames.resize(15);
    for (int i = 0; i < 15; ++i) {
        std::string path = "assets/Projectiles/MortarHit/" + std::to_string(i + 1) + ".png";
        if (!_hitFrames[i].loadFromFile(path)) {
            std::cerr << "MortarShell: failed to load frame: " << path << std::endl;
        } else {
            _hitFrames[i].setSmooth(true);
        }
    }
    _texture = _hitFrames[0];
    _assetsLoaded = true;
}

// ============================================================
//  Draw — small dark circle in-flight; MortarHit animation on impact
// ============================================================

void MortarShell::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || _finished.load())
        return;

    if (_exploding.load()) {
        int frame = _currentFrame.load();
        if (frame >= static_cast<int>(_hitFrames.size()))
            return;

        std::lock_guard<std::mutex> lock(_mutex);
        sf::Sprite sprite(_hitFrames[frame]);
        sf::Vector2u sz = _hitFrames[frame].getSize();
        sprite.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
        sprite.setPosition(_position);

        float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);
        float desiredH = 100.0f * displayScale;
        sprite.setScale({desiredH / sz.y, desiredH / sz.y});

        window.draw(sprite);
    } else {
        // In-flight: draw a small dark circle at current position
        float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);
        sf::CircleShape shell(5.0f * displayScale);
        shell.setFillColor(sf::Color(40, 40, 40));
        shell.setOutlineColor(sf::Color(100, 100, 100));
        shell.setOutlineThickness(1.0f);

        std::lock_guard<std::mutex> lock(_mutex);
        shell.setOrigin({shell.getRadius(), shell.getRadius()});
        shell.setPosition(_position);
        window.draw(shell);
    }
}

// ============================================================
//  Flight loop — flies to _fixedTarget, explodes, plays animation
// ============================================================

void MortarShell::flightLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    sf::Vector2f targetPos;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        targetPos = _fixedTarget;
    }

    float speed = getSpeed();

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

        if (dist < 4.0f) {
            // Arrived at target — deal AoE damage
            if (_bloonManager) {
                _bloonManager->damageAllInRadius(targetPos, getHitRadius(), getDamage(), getLayerPenetration());
            }
            break;
        }

        sf::Vector2f step = (dir / dist) * speed * dt;
        // Prevent overshoot
        if (std::sqrt(step.x * step.x + step.y * step.y) >= dist) {
            std::lock_guard<std::mutex> lock(_mutex);
            _position = targetPos;
        } else {
            std::lock_guard<std::mutex> lock(_mutex);
            _position += step;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    // ---- explosion animation ----
    _exploding.store(true);
    _currentFrame.store(0);
    float frameTimer = 0.0f;

    while (!_stopRequested.load() && _currentFrame.load() < static_cast<int>(_hitFrames.size())) {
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
