#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"

/**
 * @class Grape
 * @brief A grape shot pellet fired by the Monkey Buccaneer's Grape Shot upgrade.
 *
 * Short-range, high-pierce pellet.  Multiple are fired in a spread pattern
 * by the Buccaneer's attackLoop.
 *
 * Asset: assets/Projectiles/Grape/1.png
 */
class Grape : public Projectile {
public:
    Grape() = default;
    ~Grape() override = default;

    int getDamage() const override { return GameConfig::instance().getInt("projectiles.grape.damage", 1); }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.grape.speed", 280.f); }
    float getMaxTravel() const override {
        return GameConfig::instance().getFloat("projectiles.grape.max_travel", 220.f);
    }
    int getPierceCount() const override { return GameConfig::instance().getInt("projectiles.grape.pierce", 3); }
    float getDrawSize() const override { return GameConfig::instance().getFloat("projectiles.grape.draw_size", 14.f); }
    float getHitRadius() const override { return 8.f; }
    std::string getTypeName() const override { return "Grape"; }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.grape.asset_path", "assets/Projectiles/Grape/1.png");
    }
};
