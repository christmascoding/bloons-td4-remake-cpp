#pragma once

#include "Bloon.hpp"
#include "GameConfig.hpp"

/**
 * @class RainbowBloon
 * @brief Rank 8 bloon – one of the toughest standard bloons
 *
 * On pop spawns 2 ZebraBloons at its current position.
 */
class RainbowBloon : public Bloon {
public:
    std::string getTypeName() const override { return "Rainbow"; }
    int getRank() const override { return 8; }
    int getMaxHp() const override { return GameConfig::instance().getInt("bloons.rainbow.hp", 10); }
    float getSpeed() const override { return GameConfig::instance().getFloat("bloons.rainbow.speed", 160.0f); }
    std::string getAssetFolder() const override {
        return GameConfig::instance().getString("bloons.rainbow.asset_folder", "Bloon_10");
    }
    int getFrameCount() const override { return GameConfig::instance().getInt("bloons.rainbow.frame_count", 6); }
    int getReward() const override { return GameConfig::instance().getInt("bloons.rainbow.reward", 16); }
};
