#include "DartlingGun.hpp"
#include "Dart.hpp"
#include "LaserBeam.hpp"
#include "ProjectileManager.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <random>
#include <iostream>

static constexpr float PI = 3.14159265f;

// ============================================================
//  Computed stats
// ============================================================

float DartlingGun::getAttackSpeed() const {
    float base = GameConfig::instance().getFloat("towers.dartling_gun.attack_speed", 0.07f);
    return _barrelSpin.load() ? base * 0.5f : base;
}

// ============================================================
//  Upgrade metadata
// ============================================================

std::string DartlingGun::getUpgradeName(int tier) const {
    switch (tier) {
        case 1: return "Steady Barrels";
        case 2: return "Powerful Shots";
        case 3: return "Increased Barrel Spin";
        case 4: return "Laser Cannon";
        default: return "";
    }
}

int DartlingGun::getUpgradeCost(int tier) const {
    auto& cfg = GameConfig::instance();
    switch (tier) {
        case 1: return cfg.scaledCost(cfg.getInt("towers.dartling_gun.upgrade_1.cost",   215));
        case 2: return cfg.scaledCost(cfg.getInt("towers.dartling_gun.upgrade_2.cost",   510));
        case 3: return cfg.scaledCost(cfg.getInt("towers.dartling_gun.upgrade_3.cost",  2125));
        case 4: return cfg.scaledCost(cfg.getInt("towers.dartling_gun.upgrade_4.cost", 12750));
        default: return 0;
    }
}

std::string DartlingGun::getUpgradeDescription(int tier) const {
    switch (tier) {
        case 1: return "Steady barrels reduces the spread of fired darts.";
        case 2: return "Darts fly faster and pop up to 3 bloons each.";
        case 3: return "Fires much faster — twice the attack rate.";
        case 4: return "Rapid laser bursts with no spread, massive bloon damage.";
        default: return "";
    }
}

void DartlingGun::applyUpgrade(int newLevel) {
    switch (newLevel) {
        case 1: _spreadAngle.store(3.f);                              break;
        case 2: _dartPierce.store(3);                                 break;
        case 3: _barrelSpin.store(true);                              break;
        case 4: _barrelSpin.store(true); _laserCannon.store(true);    break;
        default: break;
    }
    _upgradeLevel.store(newLevel);
}

// ============================================================
//  Asset loading
// ============================================================

void DartlingGun::loadAssets() {
    Tower::loadAssets();
    if (_extraAssetsLoaded) return;

    auto loadTex = [](sf::Texture& tex, const std::string& path) {
        if (!tex.loadFromFile(path))
            std::cerr << "DartlingGun: failed to load: " << path << "\n";
        else
            tex.setSmooth(true);
    };

    loadTex(_blueTex, "assets/Misc/tower_gatlinggun_blue/1.png");
    loadTex(_redTex,  "assets/Misc/tower_gatlinggun_red/1.png");
    _extraAssetsLoaded = true;
}

// ============================================================
//  Rendering
// ============================================================

void DartlingGun::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || !_extraAssetsLoaded) return;

    sf::Vector2f pos;
    float        rotDeg;
    bool         laser, spin;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        pos    = _position;
        rotDeg = _rotationDeg;
        laser  = _laserCannon.load();
        spin   = _barrelSpin.load();
    }

    const float desiredH = 50.0f;
    auto drawRotatedTex = [&](const sf::Texture& tex) {
        if (tex.getSize().x == 0) return;
        sf::Sprite spr(tex);
        sf::Vector2u sz = tex.getSize();
        spr.setOrigin({sz.x / 2.f, sz.y / 2.f});
        spr.setPosition(pos);
        spr.setScale({desiredH / sz.y, desiredH / sz.y});
        spr.setRotation(sf::degrees(rotDeg + 90.f));
        window.draw(spr);
    };

    if (laser) { drawRotatedTex(_redTex);  return; }
    if (spin)  { drawRotatedTex(_blueTex); return; }
    if (_placeFrames.empty()) return;
    drawRotatedTex(_placeFrames[0]);
}

// ============================================================
//  Attack loop  (child thread)
// ============================================================

void DartlingGun::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    Dart      protoDart;  protoDart.loadAssets();
    LaserBeam protoLaser; protoLaser.loadAssets();

    std::mt19937 rng(std::random_device{}());

    while (!_stopRequested.load() && _active.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.1f) dt = 0.1f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        sf::Vector2f pos, mouseTarget;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos         = _position;
            mouseTarget = _mouseTarget;
        }

        float dx   = mouseTarget.x - pos.x;
        float dy   = mouseTarget.y - pos.y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist > 1.0f) {
            float angle = std::atan2(dy, dx) * 180.0f / PI;
            std::lock_guard<std::mutex> lock(_mutex);
            _rotationDeg = angle;
        }

        if (dist > 1.0f && _roundActive.load()) {
            bool shouldFire = false;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                _attackTimer += dt;
                if (_attackTimer >= getAttackSpeed()) {
                    _attackTimer -= getAttackSpeed();
                    shouldFire = true;
                }
            }

            if (shouldFire && _projectileManager) {
                float baseAngle = std::atan2(dy, dx) * 180.0f / PI;
                bool  isLaser   = _laserCannon.load();
                float spread    = _spreadAngle.load();

                // Apply spread (laser cannon has no spread)
                float fireAngle = baseAngle;
                if (!isLaser && spread > 0.f) {
                    std::uniform_real_distribution<float> dist2(-spread * 0.5f, spread * 0.5f);
                    fireAngle += dist2(rng);
                }

                if (isLaser) {
                    auto beam = std::make_unique<LaserBeam>();
                    beam->loadAssets();
                    beam->setBloonManager(_bloonManager);
                    beam->launch(pos, nullptr, fireAngle);
                    _projectileManager->addProjectile(std::move(beam));
                } else {
                    int pierce = _dartPierce.load();
                    auto dart = std::make_unique<Dart>();
                    dart->loadAssets();
                    dart->setPierceOverride(pierce);
                    dart->setMaxTravelOverride(2000.0f);  // cross-map range
                    dart->setBloonManager(_bloonManager);
                    dart->launch(pos, nullptr, fireAngle);
                    _projectileManager->addProjectile(std::move(dart));
                }
            }
        } else {
            std::lock_guard<std::mutex> lock(_mutex);
            _attackTimer = 0.0f;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
}
