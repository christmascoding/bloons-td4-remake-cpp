#include "MonkeyBuccaneer.hpp"
#include "Dart.hpp"
#include "Grape.hpp"
#include "BloonManager.hpp"
#include "ProjectileManager.hpp"
#include "Bloon.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <iostream>

static constexpr float PI = 3.14159265f;

// ============================================================
//  Computed stats
// ============================================================

float MonkeyBuccaneer::getRange() const {
    return GameConfig::instance().getFloat("towers.monkey_buccaneer.range", 130.0f) + _extraRange.load();
}

float MonkeyBuccaneer::getAttackSpeed() const {
    float base = GameConfig::instance().getFloat("towers.monkey_buccaneer.attack_speed", 1.0f);
    return _fasterShooting.load() ? base * 0.7f : base;
}

// ============================================================
//  Upgrade metadata
// ============================================================

std::string MonkeyBuccaneer::getUpgradeName(int tier) const {
    switch (tier) {
        case 1:
            return "Faster Shooting";
        case 2:
            return "Longer Range";
        case 3:
            return "Double Shot";
        case 4:
            return "Grape Shot";
        default:
            return "";
    }
}

int MonkeyBuccaneer::getUpgradeCost(int tier) const {
    auto& cfg = GameConfig::instance();
    switch (tier) {
        case 1:
            return cfg.scaledCost(cfg.getInt("towers.monkey_buccaneer.upgrade_1.cost", 250));
        case 2:
            return cfg.scaledCost(cfg.getInt("towers.monkey_buccaneer.upgrade_2.cost", 200));
        case 3:
            return cfg.scaledCost(cfg.getInt("towers.monkey_buccaneer.upgrade_3.cost", 350));
        case 4:
            return cfg.scaledCost(cfg.getInt("towers.monkey_buccaneer.upgrade_4.cost", 1600));
        default:
            return 0;
    }
}

std::string MonkeyBuccaneer::getUpgradeDescription(int tier) const {
    switch (tier) {
        case 1:
            return "Shoots darts 30% faster.";
        case 2:
            return "Longer cannons give increased range.";
        case 3:
            return "Fires two darts simultaneously.";
        case 4:
            return "Blasts a spread of 5 grape pellets, each popping 3 bloons.";
        default:
            return "";
    }
}

void MonkeyBuccaneer::applyUpgrade(int newLevel) {
    switch (newLevel) {
        case 1:
            _fasterShooting.store(true);
            break;
        case 2:
            _extraRange.store(25.f);
            break;
        case 3:
            _doubleShot.store(true);
            break;
        case 4:
            _doubleShot.store(true);
            _grapeShot.store(true);
            break;
        default:
            break;
    }
    _upgradeLevel.store(newLevel);
}

// ============================================================
//  Asset loading
// ============================================================

void MonkeyBuccaneer::loadAssets() {
    Tower::loadAssets();
    if (_extraAssetsLoaded)
        return;

    auto loadTex = [](sf::Texture& tex, const std::string& path) {
        if (!tex.loadFromFile(path))
            std::cerr << "MonkeyBuccaneer: failed to load texture: " << path << "\n";
        else
            tex.setSmooth(true);
    };

    loadTex(_arrowOneTex, "assets/Misc/tower_upgrades_arrows_one/1.png");
    loadTex(_arrowTwoTex, "assets/Misc/tower_upgrades_arrows_two/1.png");
    loadTex(_doubleShotTex, "assets/Misc/tower_ship_sixcannons/1.png");
    loadTex(_grapeShotTex, "assets/Misc/tower_ship_sixcannons_huge/1.png");

    _extraAssetsLoaded = true;
}

// ============================================================
//  Rendering
// ============================================================

void MonkeyBuccaneer::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || !_extraAssetsLoaded)
        return;

    sf::Vector2f pos;
    float rotDeg;
    int level;
    bool grapeShot, doubleShot;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        pos = _position;
        rotDeg = _rotationDeg;
        level = _upgradeLevel.load();
        grapeShot = _grapeShot.load();
        doubleShot = _doubleShot.load();
    }

    const float desiredH = 50.0f;

    auto drawRotatedTex = [&](const sf::Texture& tex) {
        if (tex.getSize().x == 0)
            return;
        sf::Sprite spr(tex);
        sf::Vector2u sz = tex.getSize();
        spr.setOrigin({sz.x / 2.f, sz.y / 2.f});
        spr.setPosition(pos);
        spr.setScale({desiredH / sz.y, desiredH / sz.y});
        spr.setRotation(sf::degrees(rotDeg + 90.f));
        window.draw(spr);
    };

    if (grapeShot) {
        drawRotatedTex(_grapeShotTex);
        return;
    }
    if (doubleShot) {
        drawRotatedTex(_doubleShotTex);
        return;
    }

    // Tiers 0-2: base ship + optional arrow overlay
    if (_placeFrames.empty())
        return;
    drawRotatedTex(_placeFrames[0]);

    const sf::Texture* arrowTex = (level == 1) ? &_arrowOneTex : (level == 2) ? &_arrowTwoTex : nullptr;
    if (arrowTex && arrowTex->getSize().x > 0) {
        sf::Sprite arrow(*arrowTex);
        sf::Vector2u asz = arrowTex->getSize();
        const float arrowH = 10.f;
        arrow.setScale({arrowH / asz.y, arrowH / asz.y});
        arrow.setPosition({pos.x + desiredH * 0.30f, pos.y - desiredH * 0.50f});
        window.draw(arrow);
    }
}

// ============================================================
//  Attack loop  (child thread)
// ============================================================

void MonkeyBuccaneer::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    Dart protoDart;
    protoDart.loadAssets();
    Grape protoGrape;
    protoGrape.loadAssets();

    while (!_stopRequested.load() && _active.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.1f)
            dt = 0.1f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        if (!_roundActive.load()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
            lastTime = clock::now();
            continue;
        }

        sf::Vector2f pos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos = _position;
        }

        std::shared_ptr<Bloon> target;
        if (_bloonManager) {
            float r = getEffectiveRange();
            switch (getTargetMode()) {
                case TargetMode::Last:
                    target = _bloonManager->getLastBloonInRange(pos, r);
                    break;
                case TargetMode::Strong:
                    target = _bloonManager->getStrongestBloonInRange(pos, r);
                    break;
                case TargetMode::Weak:
                    target = _bloonManager->getWeakestBloonInRange(pos, r);
                    break;
                default:
                    target = _bloonManager->getFirstBloonInRange(pos, r);
                    break;
            }
        }

        if (target) {
            sf::Vector2f tpos = target->getPosition();
            float angle = std::atan2(tpos.y - pos.y, tpos.x - pos.x) * 180.f / PI;

            bool shouldFire = false;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                _rotationDeg = angle;
                _attackTimer += dt;
                if (_attackTimer >= getAttackSpeed()) {
                    _attackTimer -= getAttackSpeed();
                    shouldFire = true;
                }
            }

            if (shouldFire && _projectileManager) {
                bool grape = _grapeShot.load();
                bool dbl = _doubleShot.load();

                if (grape) {
                    // 5 grape pellets in a spread (±24° fan)
                    const float offsets[5] = {-24.f, -12.f, 0.f, 12.f, 24.f};
                    for (float off : offsets) {
                        auto g = std::make_unique<Grape>();
                        g->loadAssets();
                        g->setBloonManager(_bloonManager);
                        g->launch(pos, nullptr, angle + off);
                        _projectileManager->addProjectile(std::move(g));
                    }
                    // Tier 4 also fires 2 homing darts simultaneously
                    const float rad2 = angle * PI / 180.f;
                    const sf::Vector2f perp2{-std::sin(rad2), std::cos(rad2)};
                    for (const sf::Vector2f sp : {pos - perp2 * 6.f, pos + perp2 * 6.f}) {
                        auto dart = std::make_unique<Dart>();
                        dart->loadAssets();
                        dart->setBloonManager(_bloonManager);
                        dart->launch(sp, target, angle);
                        _projectileManager->addProjectile(std::move(dart));
                    }
                } else if (dbl) {
                    // 2 darts side-by-side (perpendicular offset)
                    const float rad = angle * PI / 180.f;
                    const sf::Vector2f perp{-std::sin(rad), std::cos(rad)};
                    const sf::Vector2f spawnOffsets[2] = {pos - perp * 6.f, pos + perp * 6.f};
                    for (const auto& spawnPos : spawnOffsets) {
                        auto dart = std::make_unique<Dart>();
                        dart->loadAssets();
                        dart->setBloonManager(_bloonManager);
                        dart->launch(spawnPos, target, angle);
                        _projectileManager->addProjectile(std::move(dart));
                    }
                } else {
                    // Single dart
                    auto dart = std::make_unique<Dart>();
                    dart->loadAssets();
                    dart->setBloonManager(_bloonManager);
                    dart->launch(pos, target, angle);
                    _projectileManager->addProjectile(std::move(dart));
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
