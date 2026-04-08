#pragma once

#include "BoomerangProjectile.hpp"
#include "GameConfig.hpp"

/**
 * @class GlaiveProjectile
 * @brief Spinning glaive thrown by BoomerangMonkey (Glaive Thrower upgrade, tier 3).
 *
 * Single-frame spinning graphic — not an animated boomerang.
 * Pierces up to 12 bloons per throw.
 * Asset: assets/Misc/weapon_glaive_boomerangthrower/1.png
 */
class GlaiveProjectile : public BoomerangProjectile {
public:
    GlaiveProjectile() = default;
    ~GlaiveProjectile() override = default;

    int         getDamage() const override { return GameConfig::instance().getInt("projectiles.glaive.damage", 1); }
    int         getPierceCount() const override { return getChainHits(); }
    float       getSpeed() const override { return GameConfig::instance().getFloat("projectiles.glaive.speed", 520.0f); }
    float       getMaxTravel() const override {
        return (_maxTravelOverride > 0.f)
                   ? _maxTravelOverride
                   : GameConfig::instance().getFloat("projectiles.glaive.max_travel", 360.0f);
    }
    float       getDrawSize() const override { return GameConfig::instance().getFloat("projectiles.glaive.draw_size", 26.0f); }
    std::string getTypeName() const override { return "Glaive"; }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString(
            "projectiles.glaive.asset_path",
            "assets/Misc/weapon_glaive_boomerangthrower/1.png");
    }

    /// Load a single static frame (spun via animation system)
    void loadAnimFrames() override;

    int getLayerPenetration() const override { return 2; }  // glaive cuts through 2 extra layers

    /// Tower sets this to ~3x tower range.
    void setMaxTravelOverride(float dist) { _maxTravelOverride = dist; }

protected:
    virtual int getChainHits() const { return GameConfig::instance().getInt("projectiles.glaive.pierce", 7); }
    void flightLoop() override;

private:
    float _maxTravelOverride = 0.f;
};
