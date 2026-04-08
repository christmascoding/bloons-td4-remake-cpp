#pragma once

#include "Bloon.hpp"
#include "GameConfig.hpp"

/**
 * @class PinkBloon
 * @brief Rank 4 bloon – the fastest standard bloon
 *
 * On pop spawns 2 YellowBloons at its current position.
 */
class PinkBloon : public Bloon {
public:
    std::string getTypeName() const override { return "Pink"; }
    int getRank() const override { return 4; }
    int getMaxHp() const override { return GameConfig::instance().getInt("bloons.pink.hp", 5); }
    float getSpeed() const override { return GameConfig::instance().getFloat("bloons.pink.speed", 250.0f); }
    std::string getAssetFolder() const override {
        return GameConfig::instance().getString("bloons.pink.asset_folder", "Bloon_5");
    }
    int getFrameCount() const override { return GameConfig::instance().getInt("bloons.pink.frame_count", 6); }
    int getReward() const override { return GameConfig::instance().getInt("bloons.pink.reward", 6); }
};
