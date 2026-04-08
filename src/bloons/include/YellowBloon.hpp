#pragma once

#include "Bloon.hpp"
#include "GameConfig.hpp"

/**
 * @class YellowBloon
 * @brief Rank 3 bloon – fast
 *
 * On pop spawns 2 GreenBloons at its current position.
 */
class YellowBloon : public Bloon {
public:
    std::string getTypeName() const override { return "Yellow"; }
    int getRank() const override { return 3; }
    int getMaxHp() const override { return GameConfig::instance().getInt("bloons.yellow.hp", 4); }
    float getSpeed() const override { return GameConfig::instance().getFloat("bloons.yellow.speed", 200.0f); }
    std::string getAssetFolder() const override {
        return GameConfig::instance().getString("bloons.yellow.asset_folder", "Bloon_4");
    }
    int getFrameCount() const override { return GameConfig::instance().getInt("bloons.yellow.frame_count", 6); }
    int getReward() const override { return GameConfig::instance().getInt("bloons.yellow.reward", 5); }
};
