#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"

/**
 * @class Whirlwind
 * @brief Pushes bloons backward along their path. Fired by the Monkey Apprentice.
 *
 * Tier 3 (regular): no damage, removes glue and ice, up to 20 bloons.
 * Tier 4 (tempest): 1 damage, removes ice only (keeps glue), up to 120 bloons.
 */
class Whirlwind : public Projectile {
public:
    explicit Whirlwind(bool isTempest = false);
    ~Whirlwind() override = default;

    int getDamage() const override { return _isTempest ? 1 : 0; }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.whirlwind.speed", 300.0f); }
    float getMaxTravel() const override {
        return GameConfig::instance().getFloat("projectiles.whirlwind.max_travel", 380.0f);
    }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.whirlwind.asset_path", "assets/Projectiles/Plasma/1.png");
    }
    std::string getTypeName() const override { return _isTempest ? "TempestTornado" : "Whirlwind"; }
    float getDrawSize() const override {
        return GameConfig::instance().getFloat("projectiles.whirlwind.draw_size", 40.0f);
    }

    float getPushDistance() const {
        return GameConfig::instance().getFloat("projectiles.whirlwind.push_distance", 60.0f);
    }
    float getHitRadius() const override {
        return GameConfig::instance().getFloat("projectiles.whirlwind.hit_radius", 25.0f);
    }
    int getMaxBloons() const { return _isTempest ? 120 : 20; }

protected:
    void flightLoop() override;

private:
    bool _isTempest;
};
