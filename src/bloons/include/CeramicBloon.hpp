#pragma once

#include "Bloon.hpp"
#include "GameConfig.hpp"

/**
 * @class CeramicBloon
 * @brief Rank 9 bloon – very tough, lots of HP
 *
 * On pop spawns 2 RainbowBloons at its current position.
 */
class CeramicBloon : public Bloon {
public:
    std::string getTypeName() const override { return "Ceramic"; }
    int getRank() const override { return 9; }
    int getMaxHp() const override { return GameConfig::instance().getInt("bloons.ceramic.hp", 15); }
    float getSpeed() const override { return GameConfig::instance().getFloat("bloons.ceramic.speed", 140.0f); }
    std::string getAssetFolder() const override {
        return GameConfig::instance().getString("bloons.ceramic.asset_folder", "Bloon_12");
    }
    int getFrameCount() const override { return GameConfig::instance().getInt("bloons.ceramic.frame_count", 6); }
    int getReward() const override { return GameConfig::instance().getInt("bloons.ceramic.reward", 25); }
    bool isSlowable() const override { return false; }  // glue hits but doesn't slow
};
