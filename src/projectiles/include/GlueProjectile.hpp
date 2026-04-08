#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"

/**
 * @class GlueProjectile
 * @brief A blob of glue fired by the Glue Gunner.
 *
 * Deals no damage but slows any bloon it hits to `glue.slow_factor` of
 * its normal speed for `glue.slow_duration` seconds.
 *
 * Upgrade parameters (set by GlueGunner before launch):
 *   _durationMul     – multiplier for slow duration (Stickier Glue: 3×)
 *   _soak            – if true, affects ceramics too (Glue Soak)
 *   _corrosive       – if true, deals 1 damage every 2 s (Corrosive Glue)
 *   _splatter        – if true, applies glue to AoE radius (Glue Splatter)
 *   _splatterRadius  – AoE radius for splatter (px)
 */
class GlueProjectile : public Projectile {
public:
    GlueProjectile() = default;
    ~GlueProjectile() override = default;

    int getDamage() const override { return 0; }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.glue.speed", 350.0f); }
    float getMaxTravel() const override {
        return GameConfig::instance().getFloat("projectiles.glue.max_travel", 300.0f);
    }
    int getPierceCount() const override {
        if (_splatter) return 20;
        if (_soak)     return 3;
        return 1;
    }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.glue.asset_path", "assets/Projectiles/Glue/1.png");
    }
    std::string getTypeName() const override { return "Glue"; }
    float getDrawSize() const override { return GameConfig::instance().getFloat("projectiles.glue.draw_size", 18.0f); }
    float getHitRadius() const override { return GameConfig::instance().getFloat("projectiles.glue.hit_radius", 16.0f); }
    bool isHoming() const override { return true; }

    // --- upgrade flags (set by GlueGunner before launch) ---
    void setDurationMultiplier(float mul) { _durationMul = mul; }
    void setSoak(bool v)                  { _soak = v; }
    void setCorrosive(bool v)             { _corrosive = v; }
    void setSplatter(bool v, float radius) { _splatter = v; _splatterRadius = radius; }

protected:
    void flightLoop() override;
    void onHit(std::shared_ptr<Bloon> target) override;

private:
    float _durationMul     = 1.0f;
    bool  _soak            = false;
    bool  _corrosive       = false;
    bool  _splatter        = false;
    float _splatterRadius  = 80.0f;
};
