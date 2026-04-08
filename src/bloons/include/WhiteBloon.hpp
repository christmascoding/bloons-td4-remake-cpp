#pragma once

#include "Bloon.hpp"
#include "GameConfig.hpp"

/**
 * @class WhiteBloon
 * @brief Rank 6 bloon – immune to freezing in BTD4
 *
 * On pop spawns 2 BlackBloons at its current position.
 */
class WhiteBloon : public Bloon {
public:
    std::string getTypeName() const override { return "White"; }
    int getRank() const override { return 6; }
    int getMaxHp() const override { return GameConfig::instance().getInt("bloons.white.hp", 6); }
    float getSpeed() const override { return GameConfig::instance().getFloat("bloons.white.speed", 180.0f); }
    std::string getAssetFolder() const override {
        return GameConfig::instance().getString("bloons.white.asset_folder", "Bloon_7");
    }
    int getFrameCount() const override { return GameConfig::instance().getInt("bloons.white.frame_count", 6); }
    int getReward() const override { return GameConfig::instance().getInt("bloons.white.reward", 8); }
};
