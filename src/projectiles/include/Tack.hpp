#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"

/**
 * @class Tack
 * @brief A small spike projectile fired by the Tack Shooter
 *
 * Deals 1 damage, moderate speed, short range.
 * Uses assets/Projectiles/Tack/1.png (4×16 px).
 * All parameters from config.ini [projectiles.tack].
 */
class Tack : public Projectile {
public:
    Tack() = default;
    ~Tack() override = default;

    int getDamage() const override { return GameConfig::instance().getInt("projectiles.tack.damage", 1); }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.tack.speed", 350.0f); }
    float getMaxTravel() const override {
        return GameConfig::instance().getFloat("projectiles.tack.max_travel", 100.0f);
    }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.tack.asset_path", "assets/Projectiles/Tack/1.png");
    }
    std::string getTypeName() const override { return "Tack"; }
};
