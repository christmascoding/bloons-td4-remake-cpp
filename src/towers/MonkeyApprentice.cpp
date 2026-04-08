#include "MonkeyApprentice.hpp"
#include "PlasmaOrb.hpp"
#include "Fireball.hpp"
#include "Whirlwind.hpp"
#include "BloonManager.hpp"
#include "ProjectileManager.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <cstdlib>

// ============================================================
//  Upgrade metadata
// ============================================================

std::string MonkeyApprentice::getUpgradeName(int tier) const {
    switch (tier) {
        case 1:
            return "Intense Magic";
        case 2:
            return "Fireball";
        case 3:
            return "Summon Whirlwind";
        case 4:
            return "Tempest Tornado";
        default:
            return "";
    }
}

int MonkeyApprentice::getUpgradeCost(int tier) const {
    switch (tier) {
        case 1:
            return GameConfig::instance().getInt("towers.monkey_apprentice.upgrade_1.cost", 255);
        case 2:
            return GameConfig::instance().getInt("towers.monkey_apprentice.upgrade_2.cost", 255);
        case 3:
            return GameConfig::instance().getInt("towers.monkey_apprentice.upgrade_3.cost", 1700);
        case 4:
            return GameConfig::instance().getInt("towers.monkey_apprentice.upgrade_4.cost", 6800);
        default:
            return 0;
    }
}

std::string MonkeyApprentice::getUpgradeDescription(int tier) const {
    switch (tier) {
        case 1:
            return "Magic orb pops up to 7 bloons at once.";
        case 2:
            return "1/3 chance to hurl a fireball that splashes 11 bloons.";
        case 3:
            return "1/4 chance to summon a whirlwind that blows bloons back.";
        case 4:
            return "Whirlwind upgraded to tornado — pops and blows back up to 120 bloons.";
        default:
            return "";
    }
}

void MonkeyApprentice::applyUpgrade(int newLevel) {
    switch (newLevel) {
        case 1:
            _orbPierce.store(7);
            break;
        case 2:
            _hasFireball.store(true);
            break;
        case 3:
            _hasWhirlwind.store(true);
            break;
        case 4:
            _hasWhirlwind.store(true);
            _hasTempest.store(true);
            break;
        default:
            break;
    }
    _upgradeLevel.store(newLevel);
}

// ============================================================
//  Attack loop  (child thread)
// ============================================================

void MonkeyApprentice::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    // Pre-load projectile assets once
    PlasmaOrb protoOrb;
    protoOrb.loadAssets();
    Fireball protoFB;
    protoFB.loadAssets();
    Whirlwind protoWW(false);
    protoWW.loadAssets();
    Whirlwind protoTornado(true);
    protoTornado.loadAssets();

    while (!_stopRequested.load() && _active.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.1f)
            dt = 0.1f;
        dt *= GameConfig::instance().getSpeedMultiplier();

        if (!_roundActive.load()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
            continue;
        }

        sf::Vector2f pos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos = _position;
        }

        std::shared_ptr<Bloon> target;
        if (_bloonManager) {
            target = _bloonManager->getFirstBloonInRange(pos, getEffectiveRange());
        }

        if (target) {
            sf::Vector2f tpos = target->getPosition();
            float dx = tpos.x - pos.x;
            float dy = tpos.y - pos.y;
            float angle = std::atan2(dy, dx) * 180.0f / 3.14159265f;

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
                // Always fire a PlasmaOrb
                auto orb = std::make_unique<PlasmaOrb>();
                orb->loadAssets();
                orb->setPierceOverride(_orbPierce.load());
                orb->setBloonManager(_bloonManager);
                orb->launch(pos, target, angle);
                _projectileManager->addProjectile(std::move(orb));

                // Tier 2+: 1/3 chance to also fire a Fireball
                if (_hasFireball.load() && (std::rand() % 3 == 0)) {
                    auto fb = std::make_unique<Fireball>();
                    fb->loadAssets();
                    fb->setBloonManager(_bloonManager);
                    fb->launch(pos, target, angle);
                    _projectileManager->addProjectile(std::move(fb));
                }

                // Tier 3+: 1/4 chance to summon a Whirlwind/Tornado
                if (_hasWhirlwind.load() && (std::rand() % 4 == 0)) {
                    bool tempest = _hasTempest.load();
                    auto ww = std::make_unique<Whirlwind>(tempest);
                    ww->loadAssets();
                    ww->setBloonManager(_bloonManager);
                    ww->launch(pos, target, angle);
                    _projectileManager->addProjectile(std::move(ww));
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
