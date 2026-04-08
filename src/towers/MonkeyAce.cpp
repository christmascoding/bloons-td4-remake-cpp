#include "MonkeyAce.hpp"
#include "Dart.hpp"
#include "PineappleBomb.hpp"
#include "ProjectileManager.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <iostream>
#include <random>

static constexpr float PI = 3.14159265f;

// ============================================================
//  Computed stats
// ============================================================

float MonkeyAce::getAttackSpeed() const {
    float base = GameConfig::instance().getFloat("towers.monkey_ace.attack_speed", 0.8f);
    return _rapidFire.load() ? base * 0.5f : base;
}

// ============================================================
//  Upgrade metadata
// ============================================================

std::string MonkeyAce::getUpgradeName(int tier) const {
    switch (tier) {
        case 1: return "Pineapple Express";
        case 2: return "Spy Plane";
        case 3: return "Rapid Fire";
        case 4: return "Operation: Dart Storm";
        default: return "";
    }
}

int MonkeyAce::getUpgradeCost(int tier) const {
    auto& cfg = GameConfig::instance();
    switch (tier) {
        case 1: return cfg.scaledCost(cfg.getInt("towers.monkey_ace.upgrade_1.cost",  170));
        case 2: return cfg.scaledCost(cfg.getInt("towers.monkey_ace.upgrade_2.cost",  300));
        case 3: return cfg.scaledCost(cfg.getInt("towers.monkey_ace.upgrade_3.cost",  595));
        case 4: return cfg.scaledCost(cfg.getInt("towers.monkey_ace.upgrade_4.cost", 2975));
        default: return 0;
    }
}

std::string MonkeyAce::getUpgradeDescription(int tier) const {
    switch (tier) {
        case 1: return "Drops highly explosive pineapples on the path.";
        case 2: return "Fires 12 darts per volley instead of 8.";
        case 3: return "Increased attack rate — fires twice as fast.";
        case 4: return "Our darts will block out the sun — 16 darts per volley.";
        default: return "";
    }
}

void MonkeyAce::applyUpgrade(int newLevel) {
    switch (newLevel) {
        case 1: _pineappleExpress.store(true);                            break;
        case 2: _dartCount.store(12);                                     break;
        case 3: _rapidFire.store(true);                                   break;
        case 4: _rapidFire.store(true); _dartCount.store(16);             break;
        default: break;
    }
    _upgradeLevel.store(newLevel);
}

// ============================================================
//  Asset loading
// ============================================================

void MonkeyAce::loadAssets() {
    Tower::loadAssets();
    if (_extraAssetsLoaded) return;

    auto loadTex = [](sf::Texture& tex, const std::string& path) {
        if (!tex.loadFromFile(path))
            std::cerr << "MonkeyAce: failed to load: " << path << "\n";
        else
            tex.setSmooth(true);
    };

    loadTex(_coolerTex,    "assets/Misc/tower_monkeyace_coolerpropellerplane/1.png");
    loadTex(_jetTex,       "assets/Misc/tower_monkeyAce_MilitaryJet/1.png");
    loadTex(_jetMonkeyTex, "assets/Misc/tower_monkeyAce_militaryJetWithMonkey/1.png");
    _extraAssetsLoaded = true;
}

// ============================================================
//  Rendering
// ============================================================

void MonkeyAce::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || !_extraAssetsLoaded) return;

    sf::Vector2f pos;
    float        rotDeg;
    int          level;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        pos    = _position;
        rotDeg = _rotationDeg;
        level  = _upgradeLevel.load();
    }

    float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);
    const float desiredH = 55.0f * displayScale;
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

    if      (level >= 4) { drawRotatedTex(_jetMonkeyTex); return; }
    else if (level >= 3) { drawRotatedTex(_jetTex);       return; }
    else if (level >= 1) { drawRotatedTex(_coolerTex);    return; }
    else if (!_placeFrames.empty()) {
        // Base sprite has a different artwork orientation and intrinsic scale.
        // It faces right in the source image (not up like the upgraded sprites),
        // so no +90° offset is applied.  It also needs 5× the height of the
        // upgraded sprites to appear at the correct on-screen size.
        const sf::Texture& tex = _placeFrames[0];
        if (tex.getSize().x == 0) return;
        sf::Sprite spr(tex);
        sf::Vector2u sz = tex.getSize();
        spr.setOrigin({sz.x / 2.f, sz.y / 2.f});
        spr.setPosition(pos);
        const float baseH = 275.0f * displayScale;
        spr.setScale({baseH / sz.y, baseH / sz.y});
        spr.setRotation(sf::degrees(rotDeg + 180.f));
        window.draw(spr);
    }
}

// ============================================================
//  Placement preview  (5× larger ghost than default 50px)
// ============================================================

void MonkeyAce::drawPlacementPreview(sf::RenderWindow& window, sf::Vector2f pos, bool validPlacement) const {
    if (!_assetsLoaded || _placeFrames.empty()) return;

    sf::Sprite ghost(_placeFrames[0]);
    sf::Vector2u sz = _placeFrames[0].getSize();
    ghost.setOrigin({sz.x / 2.f, sz.y / 2.f});
    ghost.setPosition(pos);
    ghost.setScale({220.f / sz.y, 220.f / sz.y});  // 5× the default 44px
    ghost.setColor(validPlacement ? sf::Color(100, 255, 100, 180) : sf::Color(255, 100, 100, 180));
    window.draw(ghost);
}

// ============================================================
//  Attack loop  (child thread)
// ============================================================

void MonkeyAce::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    {
        std::lock_guard<std::mutex> lock(_mutex);
        _homePos = _position;
    }

    Dart          protoDart;    protoDart.loadAssets();
    PineappleBomb protoPineapl; protoPineapl.loadAssets();

    auto& cfg = GameConfig::instance();
    float radius    = cfg.getFloat("towers.monkey_ace.figure8_radius", 150.0f);
    float pathSpeed = cfg.getFloat("towers.monkey_ace.path_speed", 1.2f);

    float attackTimer    = 0.0f;

    // Pineapple drop every 4 seconds when Pineapple Express is active
    static constexpr float PINEAPPLE_INTERVAL = 4.0f;
    _pineappleTimer = 0.f;

    std::mt19937 rng(std::random_device{}());

    while (!_stopRequested.load() && _active.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.1f) dt = 0.1f;
        dt *= cfg.getSpeedMultiplier();

        // ---- Advance figure-eight path ----
        _pathT += pathSpeed * dt;
        if (_pathT > 2.0f * PI)
            _pathT -= 2.0f * PI;

        float px = _homePos.x + radius * std::sin(_pathT);
        float py = _homePos.y + (radius * 0.5f) * std::sin(2.0f * _pathT);

        float tx = radius * std::cos(_pathT);
        float ty = radius * std::cos(2.0f * _pathT);
        float facingAngle = std::atan2(ty, tx) * 180.0f / PI;

        {
            std::lock_guard<std::mutex> lock(_mutex);
            _position  = {px, py};
            _rotationDeg = facingAngle;  // draw adds +90° → total = facingAngle + 90°
        }

        if (_roundActive.load()) {
            // ---- Dart volley ----
            attackTimer += dt;
            if (attackTimer >= getAttackSpeed()) {
                attackTimer -= getAttackSpeed();

                if (_projectileManager) {
                    sf::Vector2f planePos{px, py};
                    int count = _dartCount.load();
                    float step = 360.0f / count;
                    for (int i = 0; i < count; ++i) {
                        float angle = i * step;
                        auto dart = std::make_unique<Dart>();
                        dart->loadAssets();
                        dart->setBloonManager(_bloonManager);
                        dart->launch(planePos, nullptr, angle);
                        _projectileManager->addProjectile(std::move(dart));
                    }
                }
            }

            // ---- Pineapple drops ----
            if (_pineappleExpress.load() && _projectileManager) {
                _pineappleTimer += dt;
                if (_pineappleTimer >= PINEAPPLE_INTERVAL) {
                    _pineappleTimer = 0.f;

                    // Drop at current plane position
                    auto bomb = std::make_unique<PineappleBomb>();
                    bomb->loadAssets();
                    bomb->setBloonManager(_bloonManager);
                    bomb->dropAt({px, py});
                    _projectileManager->addProjectile(std::move(bomb));
                }
            }
        } else {
            attackTimer = 0.0f;
            _pineappleTimer = 0.f;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
