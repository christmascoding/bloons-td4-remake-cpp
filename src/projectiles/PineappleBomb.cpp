#include "PineappleBomb.hpp"
#include "Bloon.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <iostream>
#include <chrono>

// ============================================================
//  Asset loading
// ============================================================

void PineappleBomb::loadAssets() {
    if (_assetsLoaded) return;

    // Load pineapple sprite
    std::string path = getAssetPath();
    if (!_texture.loadFromFile(path))
        std::cerr << "PineappleBomb: failed to load: " << path << "\n";
    else
        _texture.setSmooth(true);

    // Load Bomb explosion frames (reuse existing assets)
    _explosionFrames.resize(15);
    for (int i = 0; i < 15; ++i) {
        std::string p = "assets/Projectiles/Bomb/" + std::to_string(i + 1) + ".png";
        if (!_explosionFrames[i].loadFromFile(p))
            std::cerr << "PineappleBomb: failed to load explosion frame: " << p << "\n";
        else
            _explosionFrames[i].setSmooth(true);
    }

    _assetsLoaded = true;
}

// ============================================================
//  Drop (instead of launch — no flight needed)
// ============================================================

void PineappleBomb::dropAt(sf::Vector2f dropPos) {
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _position = dropPos;
        _angleDeg = 0.f;
    }
    _finished.store(false);
    _stopRequested.store(false);
    _exploding.store(false);
    _currentFrame.store(0);

    _thread = std::thread(&PineappleBomb::flightLoop, this);
}

// ============================================================
//  Flight loop — fuse then explosion
// ============================================================

void PineappleBomb::flightLoop() {
    using clock = std::chrono::steady_clock;

    // ---- Fuse phase: sit on the ground for FUSE_DURATION seconds ----
    auto fuseStart = clock::now();
    while (!_stopRequested.load()) {
        float elapsed = std::chrono::duration<float>(clock::now() - fuseStart).count();
        elapsed *= GameConfig::instance().getSpeedMultiplier();
        if (elapsed >= FUSE_DURATION) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    if (_stopRequested.load()) { _finished.store(true); return; }

    // ---- Explosion: deal AoE damage ----
    sf::Vector2f myPos;
    { std::lock_guard<std::mutex> lock(_mutex); myPos = _position; }

    if (_bloonManager)
        _bloonManager->damageAllInRadius(myPos, getExplosionRadius(), getDamage(), getLayerPenetration());

    // ---- Play explosion animation ----
    _exploding.store(true);
    _currentFrame.store(1);
    auto lastTime = clock::now();
    float frameTimer = 0.f;

    while (!_stopRequested.load() && _currentFrame.load() < static_cast<int>(_explosionFrames.size())) {
        float dt = std::chrono::duration<float>(clock::now() - lastTime).count();
        lastTime = clock::now();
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

// ============================================================
//  Draw
// ============================================================

void PineappleBomb::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || _finished.load()) return;

    const sf::Texture* tex = nullptr;
    int frame = _currentFrame.load();

    if (_exploding.load()) {
        if (frame < static_cast<int>(_explosionFrames.size()))
            tex = &_explosionFrames[frame];
        else
            return;
    } else {
        tex = &_texture;
    }

    std::lock_guard<std::mutex> lock(_mutex);
    sf::Sprite sprite(*tex);
    sf::Vector2u sz = tex->getSize();
    sprite.setOrigin({sz.x / 2.f, sz.y / 2.f});
    sprite.setPosition(_position);

    float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);
    float desiredH = (_exploding.load() ? 100.f : 28.f) * displayScale;
    float scale = desiredH / static_cast<float>(sz.y);
    sprite.setScale({scale, scale});

    window.draw(sprite);
}
