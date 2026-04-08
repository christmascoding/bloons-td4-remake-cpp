#include "DartMonkey.hpp"
#include "Dart.hpp"
#include "SpikeBall.hpp"
#include "BloonManager.hpp"
#include "ProjectileManager.hpp"
#include "Bloon.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>

namespace {
std::string debugTimestamp() {
    using namespace std::chrono;
    const auto now = system_clock::now();
    const auto t = system_clock::to_time_t(now);
    const auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%H:%M:%S") << "." << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}
}  // namespace

// ============================================================
//  Identity — computed stats
// ============================================================

float DartMonkey::getRange() const {
    float base = GameConfig::instance().getFloat("towers.dart_monkey.range", 100.0f);
    return base + _extraRange.load();
}

float DartMonkey::getAttackSpeed() const {
    float base = GameConfig::instance().getFloat("towers.dart_monkey.attack_speed", 0.8f);
    // Tier 3/4 catapult is slower by 0.5 s than the base dart monkey
    float speed = _isCatapult.load() ? (base + 0.5f) : base;
    return std::max(0.15f, speed);
}

// ============================================================
//  Upgrade metadata
// ============================================================

std::string DartMonkey::getUpgradeName(int tier) const {
    switch (tier) {
        case 1:
            return "Piercing Darts";
        case 2:
            return "Long Range Darts";
        case 3:
            return "Spike-O-Pult";
        case 4:
            return "Triple Shot";
        default:
            return "";
    }
}

int DartMonkey::getUpgradeCost(int tier) const {
    switch (tier) {
        case 1:
            return GameConfig::instance().getInt("towers.dart_monkey.upgrade_1.cost", 120);
        case 2:
            return GameConfig::instance().getInt("towers.dart_monkey.upgrade_2.cost", 75);
        case 3:
            return GameConfig::instance().getInt("towers.dart_monkey.upgrade_3.cost", 255);
        case 4:
            return GameConfig::instance().getInt("towers.dart_monkey.upgrade_4.cost", 935);
        default:
            return 0;
    }
}

std::string DartMonkey::getUpgradeDescription(int tier) const {
    switch (tier) {
        case 1:
            return "Darts can pop 2 bloons instead of 1.";
        case 2:
            return "Gives the monkey more throwing distance. +25 range.";
        case 3:
            return "Hurls giant spiked balls that pop 18 bloons each.";
        case 4:
            return "Spike-O-Pult fires three balls at once, popping 48 bloons each.";
        default:
            return "";
    }
}

void DartMonkey::applyUpgrade(int newLevel) {
    switch (newLevel) {
        case 1:
            _dartPierce.store(2);
            break;
        case 2:
            _extraRange.store(25.0f);
            break;
        case 3:
            _isCatapult.store(true);
            break;
        case 4:
            _isCatapult.store(true);
            _isTriple.store(true);
            break;
        default:
            break;
    }
    _upgradeLevel.store(newLevel);
}

// ============================================================
//  Asset loading (override — load extra overlay/catapult textures)
// ============================================================

void DartMonkey::loadAssets() {
    // Base monkey frames (handled by Tower::loadAssets)
    Tower::loadAssets();

    if (_extraAssetsLoaded)
        return;

    auto loadTex = [](sf::Texture& tex, const std::string& path) {
        if (!tex.loadFromFile(path)) {
            std::cerr << "DartMonkey: failed to load texture: " << path << std::endl;
        } else {
            tex.setSmooth(true);
        }
    };

    loadTex(_arrowOneTexture, "assets/Misc/tower_upgrades_arrows_one/1.png");
    loadTex(_arrowTwoTexture, "assets/Misc/tower_upgrades_arrows_two/1.png");
    loadTex(_catapultTexture, "assets/Misc/tower_dartmonkey_catapult_full/1.png");
    loadTex(_tripleTexture, "assets/Misc/tower_dartmonkey_catapult_triple/1.png");

    _extraAssetsLoaded = true;
}

// ============================================================
//  Rendering helpers
// ============================================================

void DartMonkey::drawMonkeyWithOverlays(sf::RenderWindow& window, sf::Vector2f pos, float rotDeg,
                                        int upgradeLevel) const {
    if (_placeFrames.empty())
        return;

    const float desiredH = 50.0f;

    // --- base monkey sprite ---
    sf::Sprite monkey(_placeFrames[0]);
    sf::Vector2u sz = _placeFrames[0].getSize();
    monkey.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
    monkey.setPosition(pos);
    float scale = desiredH / static_cast<float>(sz.y);
    monkey.setScale({scale, scale});
    monkey.setRotation(sf::degrees(rotDeg + 90.0f));
    window.draw(monkey);

    // --- upgrade arrow overlay (not rotated — always top-right) ---
    const sf::Texture* arrowTex = nullptr;
    if (upgradeLevel == 1)
        arrowTex = &_arrowOneTexture;
    if (upgradeLevel == 2)
        arrowTex = &_arrowTwoTexture;

    if (arrowTex && arrowTex->getSize().x > 0) {
        sf::Sprite arrow(*arrowTex);
        sf::Vector2u asz = arrowTex->getSize();
        // Arrow is fixed at 10 px tall (small badge, not a large overlay)
        const float arrowH = 10.0f;
        const float arrowScale = arrowH / static_cast<float>(asz.y);
        arrow.setScale({arrowScale, arrowScale});
        // Pin to top-right corner of the tower footprint
        arrow.setPosition({pos.x + desiredH * 0.30f, pos.y - desiredH * 0.50f});
        window.draw(arrow);
    }
}

void DartMonkey::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || !_extraAssetsLoaded)
        return;

    sf::Vector2f pos;
    float rotDeg;
    int level;
    bool isCatapult, isTriple;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        pos = _position;
        rotDeg = _rotationDeg;
        level = _upgradeLevel.load();
        isCatapult = _isCatapult.load();
        isTriple = _isTriple.load();
    }

    const float desiredH = 50.0f;

    if (isTriple) {
        // Tier 4: triple catapult sprite — rotates toward target like the monkey
        if (_tripleTexture.getSize().x > 0) {
            sf::Sprite spr(_tripleTexture);
            sf::Vector2u sz = _tripleTexture.getSize();
            spr.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
            spr.setPosition(pos);
            float scale = desiredH / static_cast<float>(sz.y);
            spr.setScale({scale, scale});
            spr.setRotation(sf::degrees(rotDeg + 90.0f));
            window.draw(spr);
        }
    } else if (isCatapult) {
        // Tier 3: single catapult sprite — rotates toward target
        if (_catapultTexture.getSize().x > 0) {
            sf::Sprite spr(_catapultTexture);
            sf::Vector2u sz = _catapultTexture.getSize();
            spr.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
            spr.setPosition(pos);
            float scale = desiredH / static_cast<float>(sz.y);
            spr.setScale({scale, scale});
            spr.setRotation(sf::degrees(rotDeg + 90.0f));
            window.draw(spr);
        }
    } else {
        // Tier 0–2: base monkey + optional arrow overlay
        drawMonkeyWithOverlays(window, pos, rotDeg, level);
    }
}

void DartMonkey::drawPlacementPreview(sf::RenderWindow& window, sf::Vector2f pos, bool validPlacement) const {
    // Range circle
    if (_rangeOverlayLoaded) {
        float range = getRange();
        float diameter = range * 2.0f;

        sf::Sprite circle(_rangeOverlayTex);
        sf::Vector2u csz = _rangeOverlayTex.getSize();
        circle.setOrigin({csz.x / 2.0f, csz.y / 2.0f});
        circle.setPosition(pos);
        float sc = diameter / static_cast<float>(csz.x);
        circle.setScale({sc, sc});
        circle.setColor(validPlacement ? sf::Color(0, 255, 0, 60) : sf::Color(255, 0, 0, 60));
        window.draw(circle);
    }

    if (!_assetsLoaded || !_extraAssetsLoaded)
        return;

    // Ghost sprite — tinted
    sf::Color tint = validPlacement ? sf::Color(100, 255, 100, 180) : sf::Color(255, 100, 100, 180);

    int level = _upgradeLevel.load();
    bool catapult = _isCatapult.load();
    bool triple = _isTriple.load();
    const float desiredH = 50.0f;

    const sf::Texture* mainTex = nullptr;
    if (triple)
        mainTex = &_tripleTexture;
    else if (catapult)
        mainTex = &_catapultTexture;
    else if (!_placeFrames.empty())
        mainTex = &_placeFrames[0];

    if (mainTex && mainTex->getSize().x > 0) {
        sf::Sprite ghost(*mainTex);
        sf::Vector2u sz = mainTex->getSize();
        ghost.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
        ghost.setPosition(pos);
        float scale = desiredH / static_cast<float>(sz.y);
        ghost.setScale({scale, scale});
        ghost.setColor(tint);
        window.draw(ghost);
    }

    // Arrow overlay on ghost
    if (!catapult && (level == 1 || level == 2)) {
        const sf::Texture& arrowTex = (level == 2) ? _arrowTwoTexture : _arrowOneTexture;
        if (arrowTex.getSize().x > 0) {
            sf::Sprite arrow(arrowTex);
            sf::Vector2u asz = arrowTex.getSize();
            const float arrowH = 10.0f;
            const float arrowScale = arrowH / static_cast<float>(asz.y);
            arrow.setScale({arrowScale, arrowScale});
            arrow.setPosition({pos.x + desiredH * 0.30f, pos.y - desiredH * 0.50f});
            arrow.setColor(tint);
            window.draw(arrow);
        }
    }
}

// ============================================================
//  Attack loop  (child thread)
// ============================================================

void DartMonkey::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    // Pre-load projectile assets once (both dart and spikeball variants)
    Dart protoDart;
    SpikeBall protoSpike(false);
    SpikeBall protoSpikeL(true);
    protoDart.loadAssets();
    protoSpike.loadAssets();
    protoSpikeL.loadAssets();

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

        // Target acquisition
        std::shared_ptr<Bloon> target;
        if (_bloonManager) {
            float range = getEffectiveRange();
            switch (getTargetMode()) {
                case TargetMode::Last:
                    target = _bloonManager->getLastBloonInRange(pos, range);
                    break;
                case TargetMode::Strong:
                    target = _bloonManager->getStrongestBloonInRange(pos, range);
                    break;
                case TargetMode::Weak:
                    target = _bloonManager->getWeakestBloonInRange(pos, range);
                    break;
                case TargetMode::First:
                default:
                    target = _bloonManager->getFirstBloonInRange(pos, range);
                    break;
            }
        }

        if (target) {
            sf::Vector2f tpos = target->getPosition();
            float dx = tpos.x - pos.x;
            float dy = tpos.y - pos.y;
            float angle = std::atan2(dy, dx) * 180.0f / 3.14159265f;

            {
                std::lock_guard<std::mutex> lock(_mutex);
                _rotationDeg = angle;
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
                bool catapult = _isCatapult.load();
                bool triple = _isTriple.load();
                int pierce = _dartPierce.load();

                if (!catapult) {
                    // Tier 0 / 1 / 2: shoot a dart with configured pierce
                    auto dart = std::make_unique<Dart>();
                    dart->loadAssets();
                    dart->setPierceOverride(pierce);
                    dart->setBloonManager(_bloonManager);
                    dart->launch(pos, target, angle);
                    // clang-format off
                    printf("[%s] [TOWER_FIRE] tower=DartMonkey projectile=Dart pierce=%d "
                           "from=(%.1f,%.1f) angle=%.1f\n",
                           debugTimestamp().c_str(), pierce, pos.x, pos.y, angle);
                    // clang-format on
                    _projectileManager->addProjectile(std::move(dart));

                } else if (!triple) {
                    // Tier 3: single SpikeBall (pierce 18)
                    auto ball = std::make_unique<SpikeBall>(false);
                    ball->loadAssets();
                    ball->setBloonManager(_bloonManager);
                    ball->launch(pos, target, angle);
                    // clang-format off
                    printf("[%s] [TOWER_FIRE] tower=DartMonkey(Catapult) projectile=SpikeBall "
                           "from=(%.1f,%.1f) angle=%.1f\n",
                           debugTimestamp().c_str(), pos.x, pos.y, angle);
                    // clang-format on
                    _projectileManager->addProjectile(std::move(ball));

                } else {
                    // Tier 4: three large SpikeBalls launched side-by-side.
                    // Offset spawn positions perpendicular to travel direction so
                    // all three fly parallel (not in a fan that spreads behind).
                    constexpr float SIDE_OFFSET = 12.0f;  // pixels between balls
                    const float rad = angle * 3.14159265f / 180.0f;
                    // Perpendicular unit vector (rotate travel dir 90°)
                    const sf::Vector2f perp{-std::sin(rad), std::cos(rad)};
                    const sf::Vector2f offsets[3] = {pos - perp * SIDE_OFFSET, pos, pos + perp * SIDE_OFFSET};
                    for (const auto& spawnPos : offsets) {
                        auto ball = std::make_unique<SpikeBall>(true);
                        ball->loadAssets();
                        ball->setBloonManager(_bloonManager);
                        ball->launch(spawnPos, nullptr, angle);
                        _projectileManager->addProjectile(std::move(ball));
                    }
                    // clang-format off
                    printf("[%s] [TOWER_FIRE] tower=DartMonkey(TripleShot) "
                           "projectile=SpikeBallLarge x3 from=(%.1f,%.1f) angle=%.1f\n",
                           debugTimestamp().c_str(), pos.x, pos.y, angle);
                    // clang-format on
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
