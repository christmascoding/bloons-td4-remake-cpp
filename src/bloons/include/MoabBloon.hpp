#pragma once

#include "Bloon.hpp"
#include "GameConfig.hpp"

/**
 * @class MoabBloon
 * @brief Rank 10 – Massive Ornary Air Blimp, the ultimate bloon
 *
 * On pop spawns 2 CeramicBloons at its current position.
 */
class MoabBloon : public Bloon {
public:
    std::string getTypeName() const override { return "MOAB"; }
    int getRank() const override { return 10; }
    int getMaxHp() const override { return GameConfig::instance().getInt("bloons.moab.hp", 200); }
    float getSpeed() const override { return GameConfig::instance().getFloat("bloons.moab.speed", 50.0f); }
    std::string getAssetFolder() const override {
        return GameConfig::instance().getString("bloons.moab.asset_folder", "Bloon_13");
    }
    int getFrameCount() const override { return GameConfig::instance().getInt("bloons.moab.frame_count", 6); }
    int getReward() const override { return GameConfig::instance().getInt("bloons.moab.reward", 100); }
};
