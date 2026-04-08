#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"

/**
 * @class LaserBeam
 * @brief Laser projectile fired by SuperMonkey (Laser Vision upgrade, tier 2).
 *
 * High speed, pierces multiple bloons, and can pop frozen/lead bloons.
 * Asset: assets/Misc/weapons_supermonkey_lasers_/1.png
 */
class LaserBeam : public Projectile {
public:
    LaserBeam() = default;
    ~LaserBeam() override = default;

    int getDamage() const override { return GameConfig::instance().getInt("projectiles.laser_beam.damage", 1); }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.laser_beam.speed", 700.f); }
    float getMaxTravel() const override {
        return GameConfig::instance().getFloat("projectiles.laser_beam.max_travel", 500.f);
    }
    int getPierceCount() const override { return 9999; }  // laser never stops
    float getDrawSize() const override {
        return GameConfig::instance().getFloat("projectiles.laser_beam.draw_size", 18.f);
    }
    float getHitRadius() const override { return 14.f; }
    bool isHoming()          const override { return false; }   // flies straight, pierces multiple
    bool canHitFrozen()      const override { return true; }
    int  getLayerPenetration() const override { return 2; }  // laser slices through 2 extra layers
    std::string getTypeName() const override { return "LaserBeam"; }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.laser_beam.asset_path",
                                                "assets/Misc/weapons_supermonkey_lasers_/1.png");
    }
};
