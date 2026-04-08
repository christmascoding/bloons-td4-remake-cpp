#pragma once

#include "Bloon.hpp"
#include "GameConfig.hpp"

/**
 * @class BlueBloon
 * @brief Rank 1 bloon – slightly tougher than Red
 *
 * On pop spawns 2 RedBloons at its current position.
 */
class BlueBloon : public Bloon {
public:
    std::string getTypeName() const override { return "Blue"; }
    int getRank() const override { return 1; }
    int getMaxHp() const override { return GameConfig::instance().getInt("bloons.blue.hp", 2); }
    float getSpeed() const override { return GameConfig::instance().getFloat("bloons.blue.speed", 130.0f); }
    std::string getAssetFolder() const override {
        return GameConfig::instance().getString("bloons.blue.asset_folder", "Bloon_2");
    }
    int getFrameCount() const override { return GameConfig::instance().getInt("bloons.blue.frame_count", 6); }
    int getReward() const override { return GameConfig::instance().getInt("bloons.blue.reward", 3); }
};
