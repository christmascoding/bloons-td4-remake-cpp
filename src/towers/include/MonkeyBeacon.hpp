#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"

/**
 * @class MonkeyBeacon
 * @brief Support tower — boosts the attack range of all towers within its radius.
 *
 * The Beacon itself does not attack.  TowerManager::applyBeaconEffects() calls
 * setRangeMultiplier() on every tower inside this tower's range each frame,
 * granting a configurable range bonus (default +20%).
 *
 * All parameters are read from config.ini [towers.monkey_beacon].
 */
class MonkeyBeacon : public Tower {
public:
    MonkeyBeacon() = default;
    ~MonkeyBeacon() override = default;

    std::string getName() const override {
        return GameConfig::instance().getString("towers.monkey_beacon.name", "Monkey Beacon");
    }
    int getCost() const override { return GameConfig::instance().getInt("towers.monkey_beacon.cost", 1500); }
    float getRange() const override { return GameConfig::instance().getFloat("towers.monkey_beacon.range", 130.0f); }
    float getAttackSpeed() const override { return 1.0f; }  // unused — Beacon never attacks
    std::string getPlaceAssetDir() const override {
        return GameConfig::instance().getString("towers.monkey_beacon.place_asset_dir", "MonkeyBeacon");
    }
    int getPlaceFrameCount() const override {
        return GameConfig::instance().getInt("towers.monkey_beacon.place_frame_count", 5);
    }
    float getRotationOffset() const override { return 0.0f; }  // static structure

    float getRangeMultiplierBonus() const {
        return GameConfig::instance().getFloat("towers.monkey_beacon.range_multiplier", 1.2f);
    }

protected:
    void attackLoop() override;
};
