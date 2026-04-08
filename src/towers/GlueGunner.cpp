#include "GlueGunner.hpp"
#include "GlueProjectile.hpp"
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

float GlueGunner::getAttackSpeed() const {
    float base = GameConfig::instance().getFloat("towers.glue_gunner.attack_speed", 1.5f);
    if (_splatter.load()) return base * 0.55f;
    if (_corrosive.load()) return base * 0.65f;
    if (_glueSoak.load()) return base * 0.80f;
    if (_stickyGlue.load()) return base * 0.90f;
    return base;
}

// ============================================================
//  Upgrade metadata
// ============================================================

std::string GlueGunner::getUpgradeName(int tier) const {
    switch (tier) {
        case 1: return "Stickier Glue";
        case 2: return "Glue Soak";
        case 3: return "Corrosive Glue";
        case 4: return "Glue Splatter";
        default: return "";
    }
}

int GlueGunner::getUpgradeCost(int tier) const {
    auto& cfg = GameConfig::instance();
    switch (tier) {
        case 1: return cfg.scaledCost(cfg.getInt("towers.glue_gunner.upgrade_1.cost",  100));
        case 2: return cfg.scaledCost(cfg.getInt("towers.glue_gunner.upgrade_2.cost",  170));
        case 3: return cfg.scaledCost(cfg.getInt("towers.glue_gunner.upgrade_3.cost",  255));
        case 4: return cfg.scaledCost(cfg.getInt("towers.glue_gunner.upgrade_4.cost", 2550));
        default: return 0;
    }
}

std::string GlueGunner::getUpgradeDescription(int tier) const {
    switch (tier) {
        case 1: return "Makes glue last much longer.";
        case 2: return "Glue soaks through all layers of bloons.";
        case 3: return "Glue eats through bloons, dissolving them every 2 seconds.";
        case 4: return "Affects a large area around impact, soaking up to 20 bloons.";
        default: return "";
    }
}

void GlueGunner::applyUpgrade(int newLevel) {
    switch (newLevel) {
        case 1: _stickyGlue.store(true);                                    break;
        case 2: _stickyGlue.store(true); _glueSoak.store(true);             break;
        case 3: _stickyGlue.store(true); _glueSoak.store(true);
                _corrosive.store(true);                                     break;
        case 4: _stickyGlue.store(true); _glueSoak.store(true);
                _corrosive.store(true);  _splatter.store(true);             break;
        default: break;
    }
    _upgradeLevel.store(newLevel);
}

// ============================================================
//  Asset loading
// ============================================================

void GlueGunner::loadAssets() {
    Tower::loadAssets();
    if (_extraAssetsLoaded) return;

    auto loadTex = [](sf::Texture& tex, const std::string& path) {
        if (!tex.loadFromFile(path))
            std::cerr << "GlueGunner: failed to load: " << path << "\n";
        else
            tex.setSmooth(true);
    };

    loadTex(_arrowOneTex, "assets/Misc/tower_upgrades_arrows_one/1.png");
    loadTex(_arrowTwoTex, "assets/Misc/tower_upgrades_arrows_two/1.png");
    loadTex(_purpleTex,   "assets/Misc/towers_gluegunner_purple/1.png");
    loadTex(_redTex,      "assets/Misc/towers_gluegunner_red/1.png");
    _extraAssetsLoaded = true;
}

// ============================================================
//  Rendering
// ============================================================

void GlueGunner::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || !_extraAssetsLoaded) return;

    sf::Vector2f pos;
    float rotDeg;
    int level;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        pos    = _position;
        rotDeg = _rotationDeg;
        level  = _upgradeLevel.load();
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

    if (level >= 4 && _redTex.getSize().x > 0)    { drawRotatedTex(_redTex);    return; }
    if (level >= 3 && _purpleTex.getSize().x > 0)  { drawRotatedTex(_purpleTex); return; }

    // Tiers 0-2: base sprite + arrow overlay
    if (_placeFrames.empty()) return;
    drawRotatedTex(_placeFrames[0]);

    const sf::Texture* arrowTex = (level == 1) ? &_arrowOneTex : (level == 2) ? &_arrowTwoTex : nullptr;
    if (arrowTex && arrowTex->getSize().x > 0) {
        sf::Sprite arrow(*arrowTex);
        sf::Vector2u asz = arrowTex->getSize();
        arrow.setScale({10.f / asz.y, 10.f / asz.y});
        arrow.setPosition({pos.x + desiredH * 0.30f, pos.y - desiredH * 0.50f});
        window.draw(arrow);
    }
}

// ============================================================
//  Attack loop  (child thread)
// ============================================================

void GlueGunner::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    GlueProjectile proto;
    proto.loadAssets();

    while (!_stopRequested.load() && _active.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.1f) dt = 0.1f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        sf::Vector2f pos;
        { std::lock_guard<std::mutex> lock(_mutex); pos = _position; }

        std::shared_ptr<Bloon> target;
        if (_bloonManager) {
            float r = getEffectiveRange();
            switch (getTargetMode()) {
                case TargetMode::Last:   target = _bloonManager->getLastBloonInRange(pos, r);     break;
                case TargetMode::Strong: target = _bloonManager->getStrongestBloonInRange(pos, r); break;
                case TargetMode::Weak:   target = _bloonManager->getWeakestBloonInRange(pos, r);   break;
                default:                 target = _bloonManager->getFirstBloonInRange(pos, r);     break;
            }
        }

        if (target) {
            sf::Vector2f tpos = target->getPosition();
            float angle = std::atan2(tpos.y - pos.y, tpos.x - pos.x) * 180.0f / PI;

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
                bool sticky    = _stickyGlue.load();
                bool soak      = _glueSoak.load();
                bool corrosive = _corrosive.load();
                bool splatter  = _splatter.load();

                auto glue = std::make_unique<GlueProjectile>();
                glue->loadAssets();
                glue->setBloonManager(_bloonManager);
                if (sticky)   glue->setDurationMultiplier(3.0f);
                if (soak)     glue->setSoak(true);
                if (corrosive) glue->setCorrosive(true);
                if (splatter) glue->setSplatter(true, 80.0f);
                glue->launch(pos, target, angle);
                _projectileManager->addProjectile(std::move(glue));
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
