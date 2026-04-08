#include "BombTower.hpp"
#include "Bomb.hpp"
#include "Missile.hpp"
#include "MoabMissile.hpp"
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

float BombTower::getRange() const {
    return GameConfig::instance().getFloat("towers.bomb_tower.range", 110.0f) + _extraRange.load();
}

float BombTower::getAttackSpeed() const {
    float base = GameConfig::instance().getFloat("towers.bomb_tower.attack_speed", 1.8f);
    if (_isMissile.load() || _isMoabMauler.load()) {
        return base * 0.50f;
    }
    return base * 0.75f;
}

// ============================================================
//  Upgrade metadata
// ============================================================

std::string BombTower::getUpgradeName(int tier) const {
    switch (tier) {
        case 1:
            return "Bigger Bombs";
        case 2:
            return "Longer Range";
        case 3:
            return "Missile Launcher";
        case 4:
            return "MOAB Mauler";
        default:
            return "";
    }
}

int BombTower::getUpgradeCost(int tier) const {
    auto& cfg = GameConfig::instance();
    switch (tier) {
        case 1:
            return cfg.scaledCost(cfg.getInt("towers.bomb_tower.upgrade_1.cost", 340));
        case 2:
            return cfg.scaledCost(cfg.getInt("towers.bomb_tower.upgrade_2.cost", 170));
        case 3:
            return cfg.scaledCost(cfg.getInt("towers.bomb_tower.upgrade_3.cost", 180));
        case 4:
            return cfg.scaledCost(cfg.getInt("towers.bomb_tower.upgrade_4.cost", 765));
        default:
            return 0;
    }
}

std::string BombTower::getUpgradeDescription(int tier) const {
    switch (tier) {
        case 1:
            return "Big bombs affect a larger area.";
        case 2:
            return "Can shoot bombs further than normal.";
        case 3:
            return "Shoots fast missiles that go faster, further and pop more.";
        case 4:
            return "Special missiles cause 10x damage to MOABs.";
        default:
            return "";
    }
}

void BombTower::applyUpgrade(int newLevel) {
    switch (newLevel) {
        case 1:
            _blastMultiplier.store(1.5f);
            break;
        case 2:
            _extraRange.store(30.0f);
            break;
        case 3:
            _isMissile.store(true);
            break;
        case 4:
            _isMissile.store(true);
            _isMoabMauler.store(true);
            break;
        default:
            break;
    }
    _upgradeLevel.store(newLevel);
}

// ============================================================
//  Asset loading
// ============================================================

void BombTower::loadAssets() {
    Tower::loadAssets();
    if (_extraAssetsLoaded)
        return;

    auto loadTex = [](sf::Texture& tex, const std::string& path) {
        if (!tex.loadFromFile(path))
            std::cerr << "BombTower: failed to load texture: " << path << "\n";
        else
            tex.setSmooth(true);
    };

    loadTex(_arrowOneTex, "assets/Misc/tower_upgrades_arrows_one/1.png");
    loadTex(_arrowTwoTex, "assets/Misc/tower_upgrades_arrows_two/1.png");
    loadTex(_missileLauncherTex, "assets/Misc/tower_BombTower_MissileLauncher/1.png");
    loadTex(_moabMaulerTex, "assets/Misc/tower_BombTower_MOABMauler/1.png");

    _extraAssetsLoaded = true;
}

// ============================================================
//  Rendering
// ============================================================

void BombTower::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || !_extraAssetsLoaded)
        return;

    sf::Vector2f pos;
    float rotDeg;
    int level;
    bool isMissile, isMoab;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        pos = _position;
        rotDeg = _rotationDeg;
        level = _upgradeLevel.load();
        isMissile = _isMissile.load();
        isMoab = _isMoabMauler.load();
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

    if (isMoab) {
        drawRotatedTex(_moabMaulerTex);
        return;
    }
    if (isMissile) {
        drawRotatedTex(_missileLauncherTex);
        return;
    }

    // Tiers 0-2: base cannon + optional arrow overlay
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

void BombTower::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    Bomb protoBomb;
    protoBomb.loadAssets();
    Missile protoMiss;
    protoMiss.loadAssets();
    MoabMissile protoMoab;
    protoMoab.loadAssets();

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
                if (_isMoabMauler.load()) {
                    auto m = std::make_unique<MoabMissile>();
                    m->loadAssets();
                    m->setBloonManager(_bloonManager);
                    m->launch(pos, target, angle);
                    _projectileManager->addProjectile(std::move(m));
                } else if (_isMissile.load()) {
                    auto m = std::make_unique<Missile>();
                    m->loadAssets();
                    m->setBloonManager(_bloonManager);
                    m->launch(pos, target, angle);
                    _projectileManager->addProjectile(std::move(m));
                } else {
                    float blastR =
                        GameConfig::instance().getFloat("projectiles.bomb.hit_radius", 30.f) * _blastMultiplier.load();
                    auto bomb = std::make_unique<Bomb>();
                    bomb->loadAssets();
                    bomb->setBloonManager(_bloonManager);
                    bomb->setBlastRadius(blastR);
                    bomb->launch(pos, target, angle);
                    _projectileManager->addProjectile(std::move(bomb));
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
