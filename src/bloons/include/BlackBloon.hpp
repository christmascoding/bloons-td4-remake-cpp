#pragma once

#include "Bloon.hpp"
#include "GameConfig.hpp"

/**
 * @class BlackBloon
 * @brief Rank 5 bloon – immune to explosions in BTD4
 *
 * On pop spawns 2 PinkBloons at its current position.
 */
class BlackBloon : public Bloon {
public:
    std::string getTypeName() const override { return "Black"; }
    int getRank() const override { return 5; }
    int getMaxHp() const override { return GameConfig::instance().getInt("bloons.black.hp", 6); }
    float getSpeed() const override { return GameConfig::instance().getFloat("bloons.black.speed", 160.0f); }
    std::string getAssetFolder() const override {
        return GameConfig::instance().getString("bloons.black.asset_folder", "Bloon_6");
    }
    int getFrameCount() const override { return GameConfig::instance().getInt("bloons.black.frame_count", 6); }
    int getReward() const override { return GameConfig::instance().getInt("bloons.black.reward", 8); }
};
