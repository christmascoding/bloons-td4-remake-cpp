#include "BoomerangMonkey.hpp"
#include "BoomerangProjectile.hpp"
#include "GlaiveProjectile.hpp"
#include "LightsaberProjectile.hpp"
#include "BloonManager.hpp"
#include "ProjectileManager.hpp"
#include "Bloon.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <iostream>

static constexpr float PI = 3.14159265f;

namespace {
class SonicBoomerangProjectile final : public GlaiveProjectile {
public:
    int getPierceCount() const override { return 3; }
    float getSpeed() const override {
        return GameConfig::instance().getFloat("projectiles.boomerang.speed", 400.0f);
    }
    float getDrawSize() const override {
        return GameConfig::instance().getFloat("projectiles.boomerang.draw_size", 35.0f) * 0.4f;
    }
    std::string getTypeName() const override { return "SonicBoomerang"; }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.boomerang.asset_path", "assets/Misc/weapon_boomerang/1.png");
    }

protected:
    int getChainHits() const override { return 3; }
};
}

// ============================================================
//  Upgrade metadata
// ============================================================

std::string BoomerangMonkey::getUpgradeName(int tier) const {
    switch (tier) {
        case 1: return "Multi Target";
        case 2: return "Sonic Boom";
        case 3: return "Glaive Thrower";
        case 4: return "Lightsabre Thrower";
        default: return "";
    }
}

int BoomerangMonkey::getUpgradeCost(int tier) const {
    auto& cfg = GameConfig::instance();
    switch (tier) {
        case 1: return cfg.scaledCost(cfg.getInt("towers.boomerang.upgrade_1.cost",  215));
        case 2: return cfg.scaledCost(cfg.getInt("towers.boomerang.upgrade_2.cost",  240));
        case 3: return cfg.scaledCost(cfg.getInt("towers.boomerang.upgrade_3.cost",   85));
        case 4: return cfg.scaledCost(cfg.getInt("towers.boomerang.upgrade_4.cost", 1575));
        default: return 0;
    }
}

std::string BoomerangMonkey::getUpgradeDescription(int tier) const {
    switch (tier) {
        case 1: return "Boomerangs will hit up to 7 bloons at once.";
        case 2: return "Sonic boomerangs smash through frozen bloons.";
        case 3: return "Glaives slice through up to 12 bloons at once.";
        case 4: return "Lightsabre slices through anything — up to 70 bloons!";
        default: return "";
    }
}

void BoomerangMonkey::applyUpgrade(int newLevel) {
    switch (newLevel) {
        case 1: /* pierce handled at launch time */                               break;
        case 2: _sonicBoom.store(true);                                           break;
        case 3: _isGlaive.store(true);                                            break;
        case 4: _isGlaive.store(true); _isLightsaber.store(true);                 break;
        default: break;
    }
    _upgradeLevel.store(newLevel);
}

// ============================================================
//  Asset loading
// ============================================================

void BoomerangMonkey::loadAssets() {
    Tower::loadAssets();
    if (_extraAssetsLoaded) return;

    auto loadTex = [](sf::Texture& tex, const std::string& path) {
        if (!tex.loadFromFile(path))
            std::cerr << "BoomerangMonkey: failed to load: " << path << "\n";
        else
            tex.setSmooth(true);
    };

    loadTex(_arrowOneTex,  "assets/Misc/tower_upgrades_arrows_one/1.png");
    loadTex(_glaiveTex,    "assets/Misc/tower_boomerang_glaivethrower/1.png");
    loadTex(_lightsabrTex, "assets/Misc/tower_boomerang_lightsabrethrower/1.png");
    _extraAssetsLoaded = true;
}

// ============================================================
//  Rendering
// ============================================================

void BoomerangMonkey::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || !_extraAssetsLoaded) return;

    sf::Vector2f pos;
    float        rotDeg;
    int          level;
    bool         lightsaber, glaive;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        pos        = _position;
        rotDeg     = _rotationDeg;
        level      = _upgradeLevel.load();
        lightsaber = _isLightsaber.load();
        glaive     = _isGlaive.load();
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

    if (lightsaber)    { drawRotatedTex(_lightsabrTex); return; }
    if (glaive)        { drawRotatedTex(_glaiveTex);    return; }
    if (_placeFrames.empty()) return;
    drawRotatedTex(_placeFrames[0]);

    // Arrow overlay for tier 1-2
    if (level >= 1 && level <= 2 && _arrowOneTex.getSize().x > 0) {
        sf::Sprite arrow(_arrowOneTex);
        sf::Vector2u asz = _arrowOneTex.getSize();
        arrow.setScale({10.f / asz.y, 10.f / asz.y});
        arrow.setPosition({pos.x + desiredH * 0.30f, pos.y - desiredH * 0.50f});
        window.draw(arrow);
    }
}

// ============================================================
//  Attack loop  (child thread)
// ============================================================

void BoomerangMonkey::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    BoomerangProjectile  protoBoomer;  protoBoomer.loadAnimFrames();
    GlaiveProjectile     protoGlaive;  protoGlaive.loadAnimFrames();
    LightsaberProjectile protoSaber;   protoSaber.loadAnimFrames();

    while (!_stopRequested.load() && _active.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.1f) dt = 0.1f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        sf::Vector2f pos;
        { std::lock_guard<std::mutex> lock(_mutex); pos = _position; }

        std::shared_ptr<Bloon> target;
        if (_bloonManager)
            target = _bloonManager->getFirstBloonInRange(pos, getEffectiveRange());

        if (target) {
            sf::Vector2f tpos = target->getPosition();
            float angle = std::atan2(tpos.y - pos.y, tpos.x - pos.x) * 180.0f / PI;

            {
                std::lock_guard<std::mutex> lock(_mutex);
                // Base tier: sprite faces up naturally, so subtract 90° so that
                // draw's +90° offset brings it back to face the bloon exactly.
                // Upgrade tiers keep the raw angle (their sprites already compensate).
                int lv = _upgradeLevel.load();
                _rotationDeg = (lv == 0) ? (angle - 90.0f) : angle;
            }

            bool canFire = false;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                _attackTimer += dt;
                if (_attackTimer >= getAttackSpeed()) {
                    _attackTimer -= getAttackSpeed();
                    canFire = true;
                }
            }

            if (canFire && _projectileManager) {
                bool isLS    = _isLightsaber.load();
                bool isGl    = _isGlaive.load();
                bool sonic   = _sonicBoom.load();
                int  level   = _upgradeLevel.load();

                const float throwAngle = angle + 90.0f;

                if (isLS) {
                    auto saber = std::make_unique<LightsaberProjectile>();
                    saber->loadAnimFrames();
                    saber->setBloonManager(_bloonManager);
                    saber->setSonicBoom(true);
                    saber->setMaxTravelOverride(getEffectiveRange() * 3.0f);
                    saber->launchBoomerang(pos, tpos, throwAngle, pos);
                    _projectileManager->addProjectile(std::move(saber));
                } else if (isGl) {
                    auto glaive = std::make_unique<GlaiveProjectile>();
                    glaive->loadAnimFrames();
                    glaive->setBloonManager(_bloonManager);
                    glaive->setSonicBoom(sonic);
                    glaive->setMaxTravelOverride(getEffectiveRange() * 3.0f);
                    glaive->launchBoomerang(pos, tpos, throwAngle, pos);
                    _projectileManager->addProjectile(std::move(glaive));
                } else if (level >= 1) {
                    // Tier 1+ uses direct chain-and-return behaviour with the centered boomerang sprite.
                    // Tier 2 enables Sonic so frozen bloons can be hit.
                    auto sonicBoomerang = std::make_unique<SonicBoomerangProjectile>();
                    sonicBoomerang->loadAnimFrames();
                    sonicBoomerang->setBloonManager(_bloonManager);
                    sonicBoomerang->setSonicBoom(sonic);
                    sonicBoomerang->setMaxTravelOverride(getEffectiveRange() * 3.0f);
                    sonicBoomerang->launchBoomerang(pos, tpos, throwAngle, pos);
                    _projectileManager->addProjectile(std::move(sonicBoomerang));
                } else {
                    // Base tier: throw that pierces up to 3 bloons then despawns (no return).
                    auto boomerang = std::make_unique<BoomerangProjectile>();
                    boomerang->setSingleFrameMode(true);
                    boomerang->setPierceOverride(3);
                    boomerang->loadAnimFrames();
                    boomerang->setBloonManager(_bloonManager);
                    boomerang->setSonicBoom(sonic);
                    boomerang->launchBoomerang(pos, tpos, throwAngle, pos);
                    _projectileManager->addProjectile(std::move(boomerang));
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
