#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"

/**
 * @class Fireball
 * @brief Splash projectile fired occasionally by the Monkey Apprentice (Fireball upgrade).
 *
 * Flies straight toward the target.  On impact it damages up to 11 bloons
 * within its explosion radius for 1 damage each.
 */
class Fireball : public Projectile {
public:
    Fireball() = default;
    ~Fireball() override = default;

    int getDamage() const override { return GameConfig::instance().getInt("projectiles.fireball.damage", 1); }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.fireball.speed", 400.0f); }
    float getMaxTravel() const override {
        return GameConfig::instance().getFloat("projectiles.fireball.max_travel", 380.0f);
    }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.fireball.asset_path", "assets/Projectiles/Bomb/1.png");
    }
    std::string getTypeName() const override { return "Fireball"; }
    float getDrawSize() const override {
        return GameConfig::instance().getFloat("projectiles.fireball.draw_size", 32.0f);
    }

    float getExplosionRadius() const {
        return GameConfig::instance().getFloat("projectiles.fireball.explosion_radius", 30.0f);
    }
    int getMaxPierce() const { return GameConfig::instance().getInt("projectiles.fireball.pierce", 11); }
    int getLayerPenetration() const override { return 2; }  // fire burns through 2 extra layers

protected:
    void flightLoop() override;
};
