#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"

/**
 * @class IceTower
 * @brief Fires ice bombs that freeze all bloons in a radius — no damage dealt.
 *
 * Uses assets/Towers/place_graphics/IceTower/ (5 frames).
 * All parameters are read from config.ini [towers.ice_tower].
 */
class IceTower : public Tower {
public:
    IceTower() = default;
    ~IceTower() override = default;

    std::string getName() const override {
        return GameConfig::instance().getString("towers.ice_tower.name", "Ice Tower");
    }
    int getCost() const override { return GameConfig::instance().getInt("towers.ice_tower.cost", 380); }
    float getRange() const override { return GameConfig::instance().getFloat("towers.ice_tower.range", 70.0f); }
    float getAttackSpeed() const override {
        return GameConfig::instance().getFloat("towers.ice_tower.attack_speed", 2.0f);
    }
    std::string getPlaceAssetDir() const override {
        return GameConfig::instance().getString("towers.ice_tower.place_asset_dir", "IceTower");
    }
    int getPlaceFrameCount() const override {
        return GameConfig::instance().getInt("towers.ice_tower.place_frame_count", 5);
    }

protected:
    void attackLoop() override;
};
