#pragma once

#include "Bloon.hpp"
#include "GameConfig.hpp"

/**
 * @class RedBloon
 * @brief The most basic bloon — 1 HP, slow speed
 *
 * Uses sprites from assets/Bloons/Bloon_1/
 * All parameters are read from config.ini [bloons.red].
 */
class RedBloon : public Bloon {
public:
    std::string getTypeName() const override { return "Red"; }
    int getRank() const override { return 0; }
    int getMaxHp() const override { return GameConfig::instance().getInt("bloons.red.hp", 1); }
    float getSpeed() const override { return GameConfig::instance().getFloat("bloons.red.speed", 100.0f); }
    std::string getAssetFolder() const override {
        return GameConfig::instance().getString("bloons.red.asset_folder", "Bloon_1");
    }
    int getFrameCount() const override { return GameConfig::instance().getInt("bloons.red.frame_count", 6); }
    int getReward() const override { return GameConfig::instance().getInt("bloons.red.reward", 2); }
};
