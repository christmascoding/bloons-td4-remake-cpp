#include "SuperMonkey.hpp"
#include "Dart.hpp"
#include "LaserBeam.hpp"
#include "PlasmaBeam.hpp"
#include "SunBeam.hpp"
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

float SuperMonkey::getRange() const {
    return GameConfig::instance().getFloat("towers.super_monkey.range", 150.0f) + _extraRange.load();
}

float SuperMonkey::getAttackSpeed() const {
    float base = GameConfig::instance().getFloat("towers.super_monkey.attack_speed", 0.06f);
    return _plasmaVision.load() ? base * 0.5f : base;
}

// ============================================================
//  Upgrade metadata
// ============================================================

std::string SuperMonkey::getUpgradeName(int tier) const {
    switch (tier) {
        case 1:
            return "Super Range";
        case 2:
            return "Laser Vision";
        case 3:
            return "Plasma Vision";
        case 4:
            return "Sun God";
        default:
            return "";
    }
}

int SuperMonkey::getUpgradeCost(int tier) const {
    auto& cfg = GameConfig::instance();
    switch (tier) {
        case 1:
            return cfg.scaledCost(cfg.getInt("towers.super_monkey.upgrade_1.cost", 1000));
        case 2:
            return cfg.scaledCost(cfg.getInt("towers.super_monkey.upgrade_2.cost", 3500));
        case 3:
            return cfg.scaledCost(cfg.getInt("towers.super_monkey.upgrade_3.cost", 4000));
        case 4:
            return cfg.scaledCost(cfg.getInt("towers.super_monkey.upgrade_4.cost", 20000));
        default:
            return 0;
    }
}

std::string SuperMonkey::getUpgradeDescription(int tier) const {
    switch (tier) {
        case 1:
            return "Vastly increases attack range.";
        case 2:
            return "Shoots laser beams that can pop frozen and lead bloons.";
        case 3:
            return "Plasma beams fire twice as fast and pierce more bloons.";
        case 4:
            return "Ascends to Sun God form, firing 3 sun beams per shot.";
        default:
            return "";
    }
}

void SuperMonkey::applyUpgrade(int newLevel) {
    switch (newLevel) {
        case 1:
            _extraRange.store(50.f);
            break;
        case 2:
            _laserVision.store(true);
            break;
        case 3:
            _laserVision.store(true);
            _plasmaVision.store(true);
            break;
        case 4:
            _laserVision.store(true);
            _plasmaVision.store(true);
            _sunGod.store(true);
            break;
        default:
            break;
    }
    _upgradeLevel.store(newLevel);
}

// ============================================================
//  Asset loading
// ============================================================

void SuperMonkey::loadAssets() {
    Tower::loadAssets();
    if (_extraAssetsLoaded)
        return;

    auto loadTex = [](sf::Texture& tex, const std::string& path) {
        if (!tex.loadFromFile(path))
            std::cerr << "SuperMonkey: failed to load texture: " << path << "\n";
        else
            tex.setSmooth(true);
    };

    loadTex(_base2Tex, "assets/Misc/tower_supermonkey_base2/1.png");
    loadTex(_laserTex, "assets/Misc/tower_supermonkey_cape_laserglasses/1.png");
    loadTex(_plasmaTex, "assets/Misc/tower_supermonkey_cape_purpleglasses/1.png");
    loadTex(_sunGodTex, "assets/Misc/towers_supermonkey_sunGod/1.png");

    _extraAssetsLoaded = true;
}

// ============================================================
//  Rendering
// ============================================================

void SuperMonkey::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || !_extraAssetsLoaded)
        return;

    sf::Vector2f pos;
    float rotDeg;
    int level;
    bool sunGod, plasma, laser;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        pos = _position;
        rotDeg = _rotationDeg;
        level = _upgradeLevel.load();
        sunGod = _sunGod.load();
        plasma = _plasmaVision.load();
        laser = _laserVision.load();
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

    if (sunGod) {
        drawRotatedTex(_sunGodTex);
        return;
    }
    if (plasma) {
        drawRotatedTex(_plasmaTex);
        return;
    }
    if (laser) {
        drawRotatedTex(_laserTex);
        return;
    }
    // Tier 0 (no upgrades): base2Tex is the plain monkey — correct rotation and size.
    // The asset is stored sideways, so use rotDeg (no +90°) and half the normal height.
    if (level == 0) {
        if (_base2Tex.getSize().x > 0) {
            sf::Sprite spr(_base2Tex);
            sf::Vector2u sz = _base2Tex.getSize();
            spr.setOrigin({sz.x / 2.f, sz.y / 2.f});
            spr.setPosition(pos);
            spr.setScale({25.f / sz.y, 25.f / sz.y});
            spr.setRotation(sf::degrees(rotDeg));  // asset already faces right, no extra +90°
            window.draw(spr);
        } else if (!_placeFrames.empty()) {
            drawRotatedTex(_placeFrames[0]);
        }
        return;
    }

    // Tier 1 (Super Range): use the standard sprite (looks "upgraded")
    if (_placeFrames.empty())
        return;
    drawRotatedTex(_placeFrames[0]);
}

// ============================================================
//  Attack loop  (child thread)
// ============================================================

void SuperMonkey::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    Dart protoDart;
    protoDart.loadAssets();
    LaserBeam protoLaser;
    protoLaser.loadAssets();
    PlasmaBeam protoPlasma;
    protoPlasma.loadAssets();
    SunBeam protoSun;
    protoSun.loadAssets();

    while (!_stopRequested.load() && _active.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.1f)
            dt = 0.1f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        sf::Vector2f pos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos = _position;
        }

        bool useLaser = _laserVision.load();
        bool usePlasma = _plasmaVision.load();
        bool useSunGod = _sunGod.load();

        std::shared_ptr<Bloon> target;
        if (_bloonManager) {
            float r = getEffectiveRange();
            // Keep target acquisition consistent across upgrades.
            std::shared_ptr<Bloon> candidate;
            switch (getTargetMode()) {
                case TargetMode::Last:
                    candidate = _bloonManager->getLastBloonInRange(pos, r);
                    break;
                case TargetMode::Strong:
                    candidate = _bloonManager->getStrongestBloonInRange(pos, r);
                    break;
                case TargetMode::Weak:
                    candidate = _bloonManager->getWeakestBloonInRange(pos, r);
                    break;
                default:
                    candidate = _bloonManager->getFirstBloonInRange(pos, r);
                    break;
            }
            if (candidate)
                target = candidate;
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
                if (useSunGod) {
                    // Center beam homes on target; side beams fan outward
                    auto center = std::make_unique<SunBeam>();
                    center->loadAssets();
                    center->setBloonManager(_bloonManager);
                    center->launch(pos, target, angle);
                    _projectileManager->addProjectile(std::move(center));

                    for (float off : {-20.f, 20.f}) {
                        auto beam = std::make_unique<SunBeam>();
                        beam->loadAssets();
                        beam->setBloonManager(_bloonManager);
                        beam->launch(pos, nullptr, angle + off);
                        _projectileManager->addProjectile(std::move(beam));
                    }
                } else if (usePlasma) {
                    // Two plasma beams side-by-side (parallel, perpendicular offset)
                    const float rad = angle * PI / 180.f;
                    const sf::Vector2f perp{-std::sin(rad), std::cos(rad)};
                    for (float side : {-5.f, 5.f}) {
                        auto beam = std::make_unique<PlasmaBeam>();
                        beam->loadAssets();
                        beam->setBloonManager(_bloonManager);
                        beam->launch(pos + perp * side, target, angle);
                        _projectileManager->addProjectile(std::move(beam));
                    }
                } else if (useLaser) {
                    // Two laser beams side-by-side (parallel, perpendicular offset)
                    const float rad = angle * PI / 180.f;
                    const sf::Vector2f perp{-std::sin(rad), std::cos(rad)};
                    for (float side : {-5.f, 5.f}) {
                        auto beam = std::make_unique<LaserBeam>();
                        beam->loadAssets();
                        beam->setBloonManager(_bloonManager);
                        beam->launch(pos + perp * side, target, angle);
                        _projectileManager->addProjectile(std::move(beam));
                    }
                } else {
                    auto dart = std::make_unique<Dart>();
                    dart->loadAssets();
                    dart->setBloonManager(_bloonManager);
                    dart->launch(pos, target, angle);
                    _projectileManager->addProjectile(std::move(dart));
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
}
