#pragma once

#include "Bloon.hpp"
#include "GameConfig.hpp"

/**
 * @class ZebraBloon
 * @brief Rank 7 bloon – striped, immune to both ice and explosions in BTD4
 *
 * On pop spawns 2 WhiteBloons at its current position.
 */
class ZebraBloon : public Bloon {
public:
    std::string getTypeName() const override { return "Zebra"; }
    int getRank() const override { return 7; }
    int getMaxHp() const override { return GameConfig::instance().getInt("bloons.zebra.hp", 8); }
    float getSpeed() const override { return GameConfig::instance().getFloat("bloons.zebra.speed", 160.0f); }
    std::string getAssetFolder() const override {
        return GameConfig::instance().getString("bloons.zebra.asset_folder", "Bloon_9");
    }
    int getFrameCount() const override { return GameConfig::instance().getInt("bloons.zebra.frame_count", 6); }
    int getReward() const override { return GameConfig::instance().getInt("bloons.zebra.reward", 12); }
};
