#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <atomic>
#include <SFML/Graphics.hpp>

/**
 * @class SuperMonkey
 * @brief Extremely fast dart-throwing tower with high range and cost.
 *
 * Upgrades (Easy costs):
 *   1 – Super Range    $1000  – +50 range
 *   2 – Laser Vision   $3500  – fires LaserBeams; can target frozen bloons
 *   3 – Plasma Vision  $4000  – fires PlasmaBeams at 2× attack rate
 *   4 – Sun God        $20000 – fires 3 SunBeams per attack in a spread
 *
 * Visuals:
 *   Tier 0  : standard SuperMonkey sprite
 *   Tier 1  : assets/Misc/tower_supermonkey_base2/1.png
 *   Tier 2  : assets/Misc/tower_supermonkey_cape_laserglasses/1.png
 *   Tier 3  : assets/Misc/tower_supermonkey_cape_purpleglasses/1.png
 *   Tier 4  : assets/Misc/towers_supermonkey_sunGod/1.png
 */
class SuperMonkey : public Tower {
public:
    SuperMonkey() = default;
    ~SuperMonkey() override = default;

    std::string getName() const override {
        return GameConfig::instance().getString("towers.super_monkey.name", "Super Monkey");
    }
    int getCost() const override { return GameConfig::instance().scaledCost(4000); }
    float getRange() const override;
    float getAttackSpeed() const override;
    std::string getPlaceAssetDir() const override { return "SuperMonkey"; }
    int getPlaceFrameCount() const override {
        return GameConfig::instance().getInt("towers.super_monkey.place_frame_count", 5);
    }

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
    std::atomic<bool> _laserVision{false};
    std::atomic<bool> _plasmaVision{false};
    std::atomic<bool> _sunGod{false};

    sf::Texture _base2Tex;
    sf::Texture _laserTex;
    sf::Texture _plasmaTex;
    sf::Texture _sunGodTex;
    bool _extraAssetsLoaded = false;
};
