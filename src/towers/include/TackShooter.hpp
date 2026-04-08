#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"

/**
 * @class TackShooter
 * @brief Shoots 8 tacks simultaneously in all directions
 *
 * Short-range area tower. Every attack fires 8 tack projectiles
 * evenly spaced at 45° intervals (N, NE, E, SE, S, SW, W, NW).
 * Uses assets/Towers/place_graphics/TackTower/ (5 frames).
 * All parameters from config.ini [towers.tack_shooter].
 */
class TackShooter : public Tower {
public:
    TackShooter() = default;
    ~TackShooter() override = default;

    std::string getName() const override {
        return GameConfig::instance().getString("towers.tack_shooter.name", "Tack Shooter");
    }
    int getCost() const override { return GameConfig::instance().getInt("towers.tack_shooter.cost", 360); }
    float getRange() const override { return GameConfig::instance().getFloat("towers.tack_shooter.range", 80.0f); }
    float getAttackSpeed() const override {
        return GameConfig::instance().getFloat("towers.tack_shooter.attack_speed", 1.4f);
    }
    std::string getPlaceAssetDir() const override {
        return GameConfig::instance().getString("towers.tack_shooter.place_asset_dir", "TackTower");
    }
    int getPlaceFrameCount() const override {
        return GameConfig::instance().getInt("towers.tack_shooter.place_frame_count", 5);
    }

protected:
    void attackLoop() override;
};
