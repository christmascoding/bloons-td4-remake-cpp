#pragma once

#include "Bloon.hpp"
#include "GameConfig.hpp"

/**
 * @class GreenBloon
 * @brief Rank 2 bloon – faster and tougher than Blue
 *
 * On pop spawns 2 BlueBloons at its current position.
 */
class GreenBloon : public Bloon {
public:
    std::string getTypeName() const override { return "Green"; }
    int getRank() const override { return 2; }
    int getMaxHp() const override { return GameConfig::instance().getInt("bloons.green.hp", 3); }
    float getSpeed() const override { return GameConfig::instance().getFloat("bloons.green.speed", 160.0f); }
    std::string getAssetFolder() const override {
        return GameConfig::instance().getString("bloons.green.asset_folder", "Bloon_3");
    }
    int getFrameCount() const override { return GameConfig::instance().getInt("bloons.green.frame_count", 6); }
    int getReward() const override { return GameConfig::instance().getInt("bloons.green.reward", 4); }
};
