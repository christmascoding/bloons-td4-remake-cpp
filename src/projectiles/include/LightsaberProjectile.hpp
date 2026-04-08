#pragma once

#include "GlaiveProjectile.hpp"
#include "GameConfig.hpp"

/**
 * @class LightsaberProjectile
 * @brief Spinning lightsaber thrown by BoomerangMonkey (Lightsabre Thrower, tier 4).
 *
 * Single-frame spinning graphic with massive pierce (70 bloons).
 * Asset: assets/Misc/weapons_lightsaber/1.png
 */
class LightsaberProjectile : public GlaiveProjectile {
public:
    LightsaberProjectile() = default;
    ~LightsaberProjectile() override = default;

    int getPierceCount() const override { return getChainHits(); }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.lightsaber.speed", 620.0f); }
    float getDrawSize() const override { return GameConfig::instance().getFloat("projectiles.lightsaber.draw_size", 30.0f); }
    bool canHitFrozen()      const override { return true; }
    int  getLayerPenetration() const override { return 4; }  // lightsaber severs 4 extra layers
    std::string getTypeName() const override { return "Lightsaber"; }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString(
            "projectiles.lightsaber.asset_path",
            "assets/Misc/weapons_lightsaber/1.png");
    }

protected:
    int getChainHits() const override { return GameConfig::instance().getInt("projectiles.lightsaber.pierce", 14); }
};
