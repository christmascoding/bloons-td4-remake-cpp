#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <vector>

/**
 * @class SpikeFactory
 * @brief Places road spikes on random nearby path segments
 *
 * The Spike Factory is placed near a street.  Periodically its attack
 * loop picks a random point on the bloon path that lies within its
 * range and spawns a RoadSpike projectile there.
 *
 * All parameters are read from config.ini [towers.spike_factory].
 *
 * The tower needs the bloon path waypoints (in window coords) so it
 * can compute which path segments are in range.  Call setPathWaypoints()
 * before place().
 */
class SpikeFactory : public Tower {
public:
    SpikeFactory() = default;
    ~SpikeFactory() override = default;

    // --- Tower interface ---
    std::string getName() const override {
        return GameConfig::instance().getString("towers.spike_factory.name", "Spike Factory");
    }
    int getCost() const override { return GameConfig::instance().getInt("towers.spike_factory.cost", 750); }
    float getRange() const override { return GameConfig::instance().getFloat("towers.spike_factory.range", 120.0f); }
    float getAttackSpeed() const override {
        return GameConfig::instance().getFloat("towers.spike_factory.attack_speed", 3.0f);
    }
    std::string getPlaceAssetDir() const override {
        return GameConfig::instance().getString("towers.spike_factory.place_asset_dir", "SpikeFactory");
    }
    int getPlaceFrameCount() const override {
        return GameConfig::instance().getInt("towers.spike_factory.place_frame_count", 5);
    }

    /// Provide the bloon-path waypoints (window coords) so the factory
    /// knows where to drop spikes.
    void setPathWaypoints(const std::vector<sf::Vector2f>& wp) { _pathWaypoints = wp; }

    /// Collect all path points within range. Returns a list of positions
    /// sampled along the path segments that fall inside the tower's radius.
    /// Public for testing.
    std::vector<sf::Vector2f> getPathPointsInRange() const;

protected:
    /// Spike-factory-specific attack loop (runs in child thread).
    void attackLoop() override;

private:
    std::vector<sf::Vector2f> _pathWaypoints;
};
