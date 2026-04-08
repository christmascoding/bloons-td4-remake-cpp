#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <atomic>
#include <SFML/Graphics.hpp>

/**
 * @class DartlingGun
 * @brief Player-controlled tower that fires darts toward the mouse cursor.
 *
 * Fires continuously in the direction of the mouse cursor with a slight spread.
 *
 * Upgrades (Easy costs):
 *   1 – Steady Barrels    $215   – reduces firing spread
 *   2 – Powerful Shots    $510   – darts pierce 3 bloons, faster travel
 *   3 – Barrel Spin       $2125  – fires 2x as fast (blue gatling sprite)
 *   4 – Laser Cannon      $12750 – fires LaserBeams with no spread (red sprite)
 */
class DartlingGun : public Tower {
public:
    DartlingGun() = default;
    ~DartlingGun() override = default;

    std::string getName()            const override { return GameConfig::instance().getString("towers.dartling_gun.name", "Dartling Gun"); }
    int         getCost()            const override { return GameConfig::instance().scaledCost(2000); }
    float       getRange()           const override { return 0.0f; }
    bool        supportsTargetMode() const override { return false; }
    float       getAttackSpeed()     const override;
    std::string getPlaceAssetDir()   const override { return "DartlingGun"; }
    int         getPlaceFrameCount() const override { return GameConfig::instance().getInt("towers.dartling_gun.place_frame_count", 5); }

    int         getMaxUpgrades()                const override { return 4; }
    std::string getUpgradeName(int tier)        const override;
    int         getUpgradeCost(int tier)        const override;
    std::string getUpgradeDescription(int tier) const override;
    void        applyUpgrade(int newLevel)            override;

    void loadAssets() override;
    void draw(sf::RenderWindow& window) const override;

protected:
    void attackLoop() override;

private:
    std::atomic<float> _spreadAngle{8.f};   // ± half this many degrees of random spread
    std::atomic<int>   _dartPierce{1};
    std::atomic<bool>  _barrelSpin{false};  // tier 3: 2x fire rate
    std::atomic<bool>  _laserCannon{false}; // tier 4: fire LaserBeams, no spread

    sf::Texture _blueTex;   // tier 3 sprite
    sf::Texture _redTex;    // tier 4 sprite
    bool        _extraAssetsLoaded = false;
};
