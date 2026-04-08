#pragma once

#include "LaserBeam.hpp"
#include "GameConfig.hpp"

/**
 * @class PlasmaBeam
 * @brief Plasma projectile fired by SuperMonkey (Plasma Vision upgrade, tier 3).
 *
 * Upgraded laser with higher pierce count.  The doubled attack rate is
 * handled in SuperMonkey::attackLoop rather than here.
 * Asset: assets/Misc/weaopns_supermonkey_purpleLaser/1.png
 */
class PlasmaBeam : public LaserBeam {
public:
    PlasmaBeam() = default;
    ~PlasmaBeam() override = default;

    int getPierceCount() const override { return 9999; }  // plasma never stops
    float getDrawSize() const override {
        return GameConfig::instance().getFloat("projectiles.plasma_beam.draw_size", 20.f);
    }
    std::string getTypeName() const override { return "PlasmaBeam"; }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.plasma_beam.asset_path",
                                                "assets/Misc/weaopns_supermonkey_purpleLaser/1.png");
    }
};
