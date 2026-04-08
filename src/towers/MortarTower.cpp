#include "MortarTower.hpp"
#include "MortarShell.hpp"
#include "ProjectileManager.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <iostream>

static constexpr float PI = 3.14159265f;

// ============================================================
//  Computed stats
// ============================================================

float MortarTower::getAttackSpeed() const {
    float base = GameConfig::instance().getFloat("towers.mortar_tower.attack_speed", 2.0f);
    return _rapidReload.load() ? base * 0.5f : base;
}

// ============================================================
//  Upgrade metadata
// ============================================================

std::string MortarTower::getUpgradeName(int tier) const {
    switch (tier) {
        case 1: return "Greater Accuracy";
        case 2: return "Rapid Reload";
        case 3: return "Bloon Buster";
        case 4: return "Mortar Battery";
        default: return "";
    }
}

int MortarTower::getUpgradeCost(int tier) const {
    auto& cfg = GameConfig::instance();
    switch (tier) {
        case 1: return cfg.scaledCost(cfg.getInt("towers.mortar_tower.upgrade_1.cost",  170));
        case 2: return cfg.scaledCost(cfg.getInt("towers.mortar_tower.upgrade_2.cost",  215));
        case 3: return cfg.scaledCost(cfg.getInt("towers.mortar_tower.upgrade_3.cost",  680));
        case 4: return cfg.scaledCost(cfg.getInt("towers.mortar_tower.upgrade_4.cost", 1700));
        default: return 0;
    }
}

std::string MortarTower::getUpgradeDescription(int tier) const {
    switch (tier) {
        case 1: return "Greatly increases the mortar's accuracy.";
        case 2: return "Faster reloading doubles firing rate.";
        case 3: return "Enormous explosions smash through 2 layers of bloons.";
        case 4: return "Fires three shells simultaneously.";
        default: return "";
    }
}

void MortarTower::applyUpgrade(int newLevel) {
    switch (newLevel) {
        case 1: _spreadPx.store(15.f);                                            break;
        case 2: _rapidReload.store(true);                                         break;
        case 3: _bloonBuster.store(true);                                         break;
        case 4: _bloonBuster.store(true); _battery.store(true);                   break;
        default: break;
    }
    _upgradeLevel.store(newLevel);
}

// ============================================================
//  Asset loading
// ============================================================

void MortarTower::loadAssets() {
    Tower::loadAssets();
    if (_extraAssetsLoaded) return;

    auto loadTex = [](sf::Texture& tex, const std::string& path) {
        if (!tex.loadFromFile(path))
            std::cerr << "MortarTower: failed to load: " << path << "\n";
        else
            tex.setSmooth(true);
    };

    loadTex(_redTex,    "assets/Misc/towers_mortar_red/1.png");
    loadTex(_tripleTex, "assets/Misc/towers_mortar_triple/1.png");
    _extraAssetsLoaded = true;
}

// ============================================================
//  Rendering
// ============================================================

void MortarTower::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || !_extraAssetsLoaded) return;

    sf::Vector2f pos;
    float        rotDeg;
    int          level;
    bool         battery;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        pos     = _position;
        rotDeg  = _rotationDeg;
        level   = _upgradeLevel.load();
        battery = _battery.load();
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

    if (battery)      { drawRotatedTex(_tripleTex); return; }
    if (level >= 2)   { drawRotatedTex(_redTex);    return; }
    if (_placeFrames.empty()) return;
    drawRotatedTex(_placeFrames[0]);
}

// ============================================================
//  Attack loop  (child thread)
// ============================================================

void MortarTower::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    MortarShell proto;
    proto.loadAssets();

    while (!_stopRequested.load() && _active.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.1f) dt = 0.1f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        if (!_roundActive.load() || !_hasTarget.load()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
            lastTime = clock::now();
            continue;
        }

        sf::Vector2f pos;
        { std::lock_guard<std::mutex> lock(_mutex); pos = _position; }

        // Rotate barrel to face target
        {
            sf::Vector2f target = _targetPos;
            float angle = std::atan2(target.y - pos.y, target.x - pos.x) * 180.0f / PI;
            std::lock_guard<std::mutex> lock(_mutex);
            _rotationDeg = angle;
        }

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
            sf::Vector2f target = _targetPos;
            float spread        = _spreadPx.load();
            bool  bust          = _bloonBuster.load();
            bool  triple        = _battery.load();

            int count = triple ? 3 : 1;
            // For triple, spread the 3 shells slightly
            const float tripleSpreads[3] = { -18.f, 0.f, 18.f };

            for (int i = 0; i < count; ++i) {
                sf::Vector2f shellTarget = target;
                if (triple) {
                    // Offset perpendicular to fire direction
                    float angle = std::atan2(target.y - pos.y, target.x - pos.x);
                    float perp = angle + PI * 0.5f;
                    shellTarget.x += std::cos(perp) * tripleSpreads[i];
                    shellTarget.y += std::sin(perp) * tripleSpreads[i];
                }

                auto shell = std::make_unique<MortarShell>();
                shell->loadAssets();
                shell->setBloonManager(_bloonManager);
                shell->setSpread(spread);
                if (bust) shell->setBlastRadiusMultiplier(2.0f);
                shell->launchAt(pos, shellTarget);
                _projectileManager->addProjectile(std::move(shell));
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
