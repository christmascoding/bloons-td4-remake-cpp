#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <atomic>
#include <SFML/Graphics.hpp>

/**
 * @class GlueGunner
 * @brief Fires glue blobs that slow bloons.
 *
 * Upgrades (Easy costs):
 *   1 – Stickier Glue   $100   – glue lasts 3× as long
 *   2 – Glue Soak       $170   – glue soaks ceramics; 3-bloon pierce
 *   3 – Corrosive Glue  $255   – glue dissolves bloons for 1 dmg / 2 s
 *   4 – Glue Splatter   $2550  – AoE glue: hits up to 20 bloons at once
 *
 * Visuals:
 *   Tiers 0-1: base GlueMonkey + arrow overlays
 *   Tier  2  : same (arrows 2)
 *   Tier  3  : assets/Misc/towers_gluegunner_purple/1.png
 *   Tier  4  : assets/Misc/towers_gluegunner_red/1.png
 */
class GlueGunner : public Tower {
public:
    GlueGunner() = default;
    ~GlueGunner() override = default;

    std::string getName() const override {
        return GameConfig::instance().getString("towers.glue_gunner.name", "Glue Gunner");
    }
    int   getCost()      const override { return GameConfig::instance().scaledCost(325); }
    float getRange()     const override { return GameConfig::instance().getFloat("towers.glue_gunner.range", 90.0f); }
    float getAttackSpeed() const override;
    std::string getPlaceAssetDir()   const override { return "GlueMonkey"; }
    int         getPlaceFrameCount() const override {
        return GameConfig::instance().getInt("towers.glue_gunner.place_frame_count", 5);
    }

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
    std::atomic<bool>  _stickyGlue{false};   // tier 1: 3× duration
    std::atomic<bool>  _glueSoak{false};     // tier 2: affects ceramics, pierce 3
    std::atomic<bool>  _corrosive{false};    // tier 3: DoT 1 dmg/2 s
    std::atomic<bool>  _splatter{false};     // tier 4: AoE slow

    sf::Texture _arrowOneTex;
    sf::Texture _arrowTwoTex;
    sf::Texture _purpleTex;    // tier 3
    sf::Texture _redTex;       // tier 4
    bool _extraAssetsLoaded = false;
};
