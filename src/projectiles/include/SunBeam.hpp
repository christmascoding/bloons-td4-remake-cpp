#pragma once

#include "PlasmaBeam.hpp"
#include "GameConfig.hpp"

/**
 * @class SunBeam
 * @brief Sun God projectile fired by SuperMonkey (Sun God upgrade, tier 4).
 *
 * Maximum pierce, deals 2 damage per hit.  Three are fired per attack in a
 * spread (handled in SuperMonkey::attackLoop).
 * Asset: assets/Misc/weapons_sunGod_Projectiles_supermonkey/1.png
 */
class SunBeam : public PlasmaBeam {
public:
    SunBeam() = default;
    ~SunBeam() override = default;

    int getDamage() const override { return GameConfig::instance().getInt("projectiles.sun_beam.damage", 2); }
    int getPierceCount() const override { return 9999; }  // Sun God obliterates everything in its path
    float getDrawSize() const override {
        return GameConfig::instance().getFloat("projectiles.sun_beam.draw_size", 22.f);
    }
    int getLayerPenetration() const override { return 4; }  // Sun God obliterates 4 extra layers
    std::string getTypeName() const override { return "SunBeam"; }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.sun_beam.asset_path",
                                                "assets/Misc/weapons_sunGod_Projectiles_supermonkey/1.png");
    }
};
