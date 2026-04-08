#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <atomic>
#include <SFML/Graphics.hpp>

/**
 * @class MonkeyBuccaneer
 * @brief Water-only tower — fires darts; upgrades to grape shot.
 *
 * Upgrades (Easy costs):
 *   1 – Faster Shooting  $250  – 30% faster attack speed
 *   2 – Longer Range     $200  – +25 range
 *   3 – Double Shot      $350  – fires 2 darts per attack
 *   4 – Grape Shot       $1600 – fires 5 grape pellets in a spread
 *
 * Visuals:
 *   Tiers 0-2: Ship sprite + arrow overlay
 *   Tier  3  : assets/Misc/tower_ship_sixcannons/1.png
 *   Tier  4  : assets/Misc/tower_ship_sixcannons_huge/1.png
 */
class MonkeyBuccaneer : public Tower {
public:
    MonkeyBuccaneer() = default;
    ~MonkeyBuccaneer() override = default;

    std::string getName() const override {
        return GameConfig::instance().getString("towers.monkey_buccaneer.name", "Monkey Buccaneer");
    }
    int getCost() const override { return GameConfig::instance().scaledCost(595); }
    float getRange() const override;
    float getAttackSpeed() const override;
    std::string getPlaceAssetDir() const override { return "Ship"; }
    int getPlaceFrameCount() const override {
        return GameConfig::instance().getInt("towers.monkey_buccaneer.place_frame_count", 5);
    }
    bool requiresLand() const override { return false; }
    bool requiresWater() const override { return true; }

    int getMaxUpgrades() const override { return 4; }
    std::string getUpgradeName(int tier) const override;
    int getUpgradeCost(int tier) const override;
    std::string getUpgradeDescription(int tier) const override;
    void applyUpgrade(int newLevel) override;

    void loadAssets() override;
    void draw(sf::RenderWindow& window) const override;

protected:
    void attackLoop() override;

private:
    std::atomic<float> _extraRange{0.f};
    std::atomic<bool> _fasterShooting{false};
    std::atomic<bool> _doubleShot{false};
    std::atomic<bool> _grapeShot{false};

    sf::Texture _arrowOneTex;
    sf::Texture _arrowTwoTex;
    sf::Texture _doubleShotTex;
    sf::Texture _grapeShotTex;
    bool _extraAssetsLoaded = false;
};
