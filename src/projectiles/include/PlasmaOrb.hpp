#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"
#include <vector>

/**
 * @class PlasmaOrb
 * @brief Purple magic ball fired by the Monkey Apprentice.
 *
 * Pierces up to 2 bloons before dissipating.  Each bloon hit takes 1 damage.
 * All parameters are read from config.ini [projectiles.plasma].
 */
class PlasmaOrb : public Projectile {
public:
    PlasmaOrb() = default;
    ~PlasmaOrb() override = default;

    int getDamage() const override { return GameConfig::instance().getInt("projectiles.plasma.damage", 1); }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.plasma.speed", 350.0f); }
    float getMaxTravel() const override {
        return GameConfig::instance().getFloat("projectiles.plasma.max_travel", 380.0f);
    }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.plasma.asset_path", "assets/Projectiles/Plasma/1.png");
    }
    std::string getTypeName() const override { return "PlasmaOrb"; }
    float getDrawSize() const override {
        return GameConfig::instance().getFloat("projectiles.plasma.draw_size", 28.0f);
    }
    int getPierce() const {
        return _pierceOverride > 0 ? _pierceOverride : GameConfig::instance().getInt("projectiles.plasma.pierce", 2);
    }

    /// Override pierce for this instance (used by Intense Magic upgrade).
    void setPierceOverride(int n) { _pierceOverride = n; }

protected:
    void flightLoop() override;

private:
    std::vector<void*> _hitBloons;  // raw-pointer ids of already-hit bloons
    int _pierceOverride = 0;        // 0 = use config default
};
