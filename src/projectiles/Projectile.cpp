#include "Projectile.hpp"
#include "Bloon.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include "AssetManager.hpp"
#include <iostream>
#include <cmath>
#include <chrono>
#include <unordered_set>

// ============================================================
//  Static members
// ============================================================

std::atomic<int> Projectile::s_liveProjectileThreads{0};

// ============================================================
//  Construction / destruction
// ============================================================

Projectile::Projectile() = default;

Projectile::~Projectile() {
    kill();
    join();
}

// ============================================================
//  Asset loading
// ============================================================

void Projectile::loadAssets() {
    if (_assetsLoaded)
        return;
    std::string path = getAssetPath();
    try {
        // Share one GPU texture across all instances of the same projectile type.
        // AssetManager::loadTexture is a no-op on subsequent calls for the same path.
        sf::Texture& cached = AssetManager::loadTexture(path, path);
        cached.setSmooth(true);
        _cachedTex = &cached;
    } catch (const std::exception& e) {
        std::cerr << "Projectile: AssetManager failed (" << e.what()
                  << "), falling back to per-instance load for: " << path << std::endl;
        if (!_texture.loadFromFile(path)) {
            std::cerr << "Projectile: failed to load sprite: " << path << std::endl;
        } else {
            _texture.setSmooth(true);
        }
    }
    _assetsLoaded = true;
}

// ============================================================
//  Launch / kill / join
// ============================================================

void Projectile::launch(sf::Vector2f from, std::shared_ptr<Bloon> target, float angleDeg) {
    // Throttle: skip the shot if too many projectile threads are already running.
    // This prevents OS thread exhaustion under heavy bloon load.
    if (s_liveProjectileThreads.load() >= MAX_PROJECTILE_THREADS) {
        _finished.store(true);
        return;
    }

    {
        std::lock_guard<std::mutex> lock(_mutex);
        _position = from;
        _target = target;  // shared_ptr → weak_ptr (safe)
        _angleDeg = angleDeg;
    }

    _finished.store(false);
    _stopRequested.store(false);

    try {
        s_liveProjectileThreads.fetch_add(1);
        _thread = std::thread([this]() {
            flightLoop();
            s_liveProjectileThreads.fetch_sub(1);
        });
    } catch (const std::exception& e) {
        std::cerr << "Projectile::launch: thread creation failed (" << e.what() << ")\n";
        s_liveProjectileThreads.fetch_sub(1);
        _finished.store(true);
    }
}

void Projectile::kill() {
    _stopRequested.store(true);
}

void Projectile::join() {
    if (_thread.joinable()) {
        _thread.join();
    }
}

// ============================================================
//  Thread-safe accessors
// ============================================================

sf::Vector2f Projectile::getPosition() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _position;
}

float Projectile::getAngle() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _angleDeg;
}

// ============================================================
//  Default flight loop  (child thread)
// ============================================================

void Projectile::flightLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    // Snapshot initial direction — keep flying straight even if bloon moves
    sf::Vector2f targetPos;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        auto tgt = _target.lock();  // try to get a shared_ptr
        if (tgt && tgt->isAlive()) {
            targetPos = tgt->getPosition();
        } else {
            // Target already gone — compute a point far along our angle
            float rad = _angleDeg * 3.14159265f / 180.0f;
            targetPos = _position + sf::Vector2f(std::cos(rad), std::sin(rad)) * 500.0f;
        }
    }

    const float speed = getSpeed();
    const float maxTravelDist = getMaxTravel();
    const bool homing = isHoming();
    const float hitRadius = getHitRadius();  // per-subclass hit radius
    float travelled = 0.0f;
    int pierceRemaining = getPierceCount();
    std::unordered_set<void*> alreadyHit;

    while (!_stopRequested.load() && !_finished.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.05f)
            dt = 0.05f;

        dt *= GameConfig::instance().getSpeedMultiplier();

        // --- Homing: update target position every tick ---
        if (homing) {
            auto tgt = _target.lock();
            if (tgt && tgt->isAlive()) {
                targetPos = tgt->getPosition();
            }
            // Target gone → keep flying to last known position
        }

        sf::Vector2f pos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos = _position;
        }

        sf::Vector2f dir = targetPos - pos;
        const float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        // --- Collision check at current position ---
        if (_bloonManager) {
            auto candidates = _bloonManager->getBloonsInRange(pos, hitRadius);
            for (auto& nearby : candidates) {
                if (!nearby || !nearby->isAlive())
                    continue;
                if (!canHitFrozen() && nearby->isFrozen())
                    continue;
                void* id = static_cast<void*>(nearby.get());
                if (alreadyHit.count(id))
                    continue;

                nearby->takeDamage(getDamage(), getLayerPenetration());
                alreadyHit.insert(id);
                onHit(nearby);
                --pierceRemaining;

                if (pierceRemaining <= 0) {
                    _finished.store(true);
                    break;
                }
            }
        } else {
            // No bloon manager: fall back to checking only the locked target
            if (dist < hitRadius) {
                auto tgt = _target.lock();
                void* id = tgt ? static_cast<void*>(tgt.get()) : nullptr;
                if (tgt && tgt->isAlive() && id && !alreadyHit.count(id) && (canHitFrozen() || !tgt->isFrozen())) {
                    tgt->takeDamage(getDamage(), getLayerPenetration());
                    alreadyHit.insert(id);
                    onHit(tgt);
                    --pierceRemaining;
                }
                if (pierceRemaining <= 0)
                    _finished.store(true);
            }
        }

        if (_finished.load())
            break;

        // --- Movement ---
        // Clamp step length to dist so the projectile NEVER overshoots
        // targetPos.  Without this, a large dt (fast-forward) makes the dart
        // fly past the target and reverse direction, creating visible jitter.
        if (dist > 0.1f) {
            const float maxStep = speed * dt;
            const float stepLen = (maxStep < dist) ? maxStep : dist;  // clamp
            const sf::Vector2f step = (dir / dist) * stepLen;
            travelled += stepLen;

            {
                std::lock_guard<std::mutex> lock(_mutex);
                _position += step;
                _angleDeg = std::atan2(dir.y, dir.x) * 180.0f / 3.14159265f;
            }
        } else {
            // Reached targetPos with no hit — bloon moved forward while we
            // were in flight. Continue in the same direction until maxTravel.
            float rad = _angleDeg * 3.14159265f / 180.0f;
            targetPos = pos + sf::Vector2f(std::cos(rad), std::sin(rad)) * maxTravelDist;
        }

        if (travelled > maxTravelDist) {
            _finished.store(true);
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    _finished.store(true);
}

// ============================================================
//  Rendering  (main thread)
// ============================================================

void Projectile::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || _finished.load())
        return;

    std::lock_guard<std::mutex> lock(_mutex);

    const sf::Texture& tex = _cachedTex ? *_cachedTex : _texture;
    sf::Sprite sprite(tex);

    sf::Vector2u sz = tex.getSize();
    sprite.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
    sprite.setPosition(_position);

    // Most sprites face up, some face right; subclasses can override the offset.
    sprite.setRotation(sf::degrees(_angleDeg + getSpriteAngleOffset()));

    float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);
    float desiredH = getDrawSize() * displayScale;
    float scale = desiredH / static_cast<float>(sz.y);
    sprite.setScale({scale, scale});

    window.draw(sprite);
}
