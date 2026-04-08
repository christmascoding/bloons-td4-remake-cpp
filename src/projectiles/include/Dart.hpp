#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"

/**
 * @class Dart
 * @brief A simple dart projectile thrown by the Dart Monkey
 *
 * Deals 1 damage, moderate speed.  Uses assets/Projectiles/Dart/1.png.
 * Runs its own child thread (inherited from Projectile).
 * All parameters are read from config.ini [projectiles.dart].
 *
 * The Piercing Darts upgrade calls setPierceOverride(2) before launch
 * to make the dart pierce through 2 bloons instead of the default 1.
 */
class Dart : public Projectile {
public:
    Dart() = default;
    ~Dart() override = default;

    int getDamage() const override { return GameConfig::instance().getInt("projectiles.dart.damage", 1); }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.dart.speed", 450.0f); }
    float getMaxTravel() const override {
        return (_maxTravelOverride > 0.f) ? _maxTravelOverride
               : GameConfig::instance().getFloat("projectiles.dart.max_travel", 400.0f);
    }
    void setMaxTravelOverride(float dist) { _maxTravelOverride = dist; }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.dart.asset_path", "assets/Projectiles/Dart/1.png");
    }
    std::string getTypeName() const override { return "Dart"; }
    int getPierceCount() const override { return _pierceOverride; }
    bool isHoming() const override { return true; }

    /// Override the pierce count for this dart instance (called by DartMonkey
    /// when the Piercing Darts upgrade is active).
    void setPierceOverride(int pierce) { _pierceOverride = pierce; }

private:
    int   _pierceOverride      = 1;      ///< Default: pop one bloon then expire
    float _maxTravelOverride   = 0.f;   ///< 0 = use config value
};
