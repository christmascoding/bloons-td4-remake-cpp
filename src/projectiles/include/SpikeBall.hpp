#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"

/**
 * @class SpikeBall
 * @brief A large spiked ball hurled by the Spike-O-Pult / Triple Shot catapult.
 *
 * Inherits the piercing flight loop from Projectile.  Pierce count,
 * damage, speed and draw size are all configurable via GameConfig so
 * that the Triple Shot upgrade can pass different values at construction.
 *
 * Config keys (under [projectiles]):
 *   spikeball.asset_path    – sprite for the normal (tier-3) ball
 *   spikeball_large.asset_path – sprite for the larger (tier-4) ball
 *   spikeball.damage        – damage per hit  (default 1)
 *   spikeball.speed         – px/s            (default 250)
 *   spikeball.max_travel    – pixels          (default 500)
 *   spikeball.pierce        – bloons per shot (default 18)
 *   spikeball_large.pierce  – bloons per shot (default 48)
 *   spikeball.draw_size     – on-screen height in px (default 28)
 *   spikeball_large.draw_size – on-screen height in px (default 36)
 */
class SpikeBall : public Projectile {
public:
    /// @param large  true = Triple Shot variant (bigger sprite, higher pierce)
    explicit SpikeBall(bool large = false) : _large(large) {}
    ~SpikeBall() override = default;

    int getDamage() const override;
    float getSpeed() const override;
    float getMaxTravel() const override;
    std::string getAssetPath() const override;
    std::string getTypeName() const override { return _large ? "SpikeBallLarge" : "SpikeBall"; }
    int getPierceCount() const override;
    float getDrawSize() const override;
    float getHitRadius() const override;
    /// SpikeBalls home in on their target so they reliably pierce through bloons.
    bool isHoming() const override { return true; }
    /// Normal ball pops 2 layers; large Triple-Shot ball pops 3 layers.
    int getLayerPenetration() const override { return _large ? 2 : 1; }

private:
    bool _large;
};
