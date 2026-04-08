#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <atomic>
#include <SFML/Graphics.hpp>

/**
 * @class BananaFarm
 * @brief Passive income tower — produces money at the end of each round.
 *
 * Does not attack. Income scales with upgrade level.
 *
 * Upgrades (Easy costs):
 *   0 – Base               –  $80 / round
 *   1 – More Bananas       $340  –  $120 / round
 *   2 – Banana Plantation  $1020 –  $250 / round   (triple farm sprite)
 *   3 – Banana Republic    $2125 –  $500 / round   (city farm sprite)
 *   4 – Banana Research Facility $8500 – $2000 / round (factory sprite)
 *
 * Visuals:
 *   Tier 0-1: base BananaFarm sprites (+ arrows for tier 1)
 *   Tier 2  : assets/Misc/towers_bananafarm_triple/1.png
 *   Tier 3  : assets/Misc/towers_bananafarm_city/1.png
 *   Tier 4  : assets/Misc/towers_bananafarm_factory/1.png
 */
class BananaFarm : public Tower {
public:
    BananaFarm() = default;
    ~BananaFarm() override = default;

    std::string getName() const override {
        return GameConfig::instance().getString("towers.banana_farm.name", "Banana Farm");
    }
    int   getCost()        const override { return GameConfig::instance().scaledCost(1100); }
    float getRange()       const override { return 0.0f; }
    float getAttackSpeed() const override { return 0.0f; }
    std::string getPlaceAssetDir()   const override { return "BananaFarm"; }
    int         getPlaceFrameCount() const override {
        return GameConfig::instance().getInt("towers.banana_farm.place_frame_count", 5);
    }
    float getDrawSize()       const override { return GameConfig::instance().getFloat("towers.banana_farm.draw_size", 75.0f); }
    float getRotationOffset() const override { return 0.0f; }  // static building

    int         getMaxUpgrades()                const override { return 4; }
    std::string getUpgradeName(int tier)        const override;
    int         getUpgradeCost(int tier)        const override;
    std::string getUpgradeDescription(int tier) const override;
    void        applyUpgrade(int newLevel)            override;

    /// Cash produced by this farm at the end of each round (scales with upgrade level).
    int getIncomePerRound() const {
        auto& cfg = GameConfig::instance();
        switch (_upgradeLevel.load()) {
            case 1: return cfg.getInt("towers.banana_farm.income_tier1",  120);
            case 2: return cfg.getInt("towers.banana_farm.income_tier2",  250);
            case 3: return cfg.getInt("towers.banana_farm.income_tier3",  500);
            case 4: return cfg.getInt("towers.banana_farm.income_tier4", 2000);
            default: return cfg.getInt("towers.banana_farm.income_per_round", 80);
        }
    }

    void loadAssets() override;
    void draw(sf::RenderWindow& window) const override;

protected:
    void attackLoop() override;

private:
    sf::Texture _arrowOneTex;
    sf::Texture _tripleTex;   // tier 2
    sf::Texture _cityTex;     // tier 3
    sf::Texture _factoryTex;  // tier 4
    bool _extraAssetsLoaded = false;
};
