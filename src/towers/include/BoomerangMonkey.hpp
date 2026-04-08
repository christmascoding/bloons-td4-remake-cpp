#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <atomic>
#include <SFML/Graphics.hpp>

/**
 * @class BoomerangMonkey
 * @brief Throws a boomerang that curves outward and returns.
 *
 * Upgrades (Easy costs):
 *   1 – Multi Target    $215  – hits up to 7 bloons per throw
 *   2 – Sonic Boom      $240  – smashes through frozen bloons
 *   3 – Glaive Thrower  $85   – throws glaives (12 pierce); new sprite
 *   4 – Lightsabre      $1575 – spinning lightsaber (70 pierce); new sprite
 */
class BoomerangMonkey : public Tower {
public:
    BoomerangMonkey() = default;
    ~BoomerangMonkey() override = default;

    std::string getName()            const override { return GameConfig::instance().getString("towers.boomerang.name", "Boomerang"); }
    int         getCost()            const override { return GameConfig::instance().scaledCost(430); }
    float       getRange()           const override { return GameConfig::instance().getFloat("towers.boomerang.range", 120.0f); }
    float       getAttackSpeed()     const override { return GameConfig::instance().getFloat("towers.boomerang.attack_speed", 1.3f); }
    std::string getPlaceAssetDir()   const override { return "BoomerangMonkey"; }
    int         getPlaceFrameCount() const override { return GameConfig::instance().getInt("towers.boomerang.place_frame_count", 5); }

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
    std::atomic<bool> _sonicBoom{false};    // tier 2: hit frozen bloons
    std::atomic<bool> _isGlaive{false};     // tier 3
    std::atomic<bool> _isLightsaber{false}; // tier 4

    sf::Texture _arrowOneTex;
    sf::Texture _glaiveTex;     // tower_boomerang_glaivethrower
    sf::Texture _lightsabrTex;  // tower_boomerang_lightsabrethrower
    bool        _extraAssetsLoaded = false;
};
