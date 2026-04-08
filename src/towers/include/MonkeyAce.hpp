#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <atomic>
#include <SFML/Graphics.hpp>

/**
 * @class MonkeyAce
 * @brief A flying tower that travels a figure-eight path and fires volleys of 8 darts.
 *
 * Upgrades (Easy costs):
 *   1 – Pineapple Express $170  – drops explosive pineapples on the path
 *   2 – Spy Plane         $300  – fires more darts (12 per volley)
 *   3 – Rapid Fire        $595  – 2x attack rate; military jet sprite
 *   4 – Dart Storm        $2975 – fires 16 darts per volley; upgraded sprite
 *
 * Visuals:
 *   Tier 0  : MonkeyAce (propeller plane)
 *   Tier 1-2: tower_monkeyace_coolerpropellerplane
 *   Tier 3  : tower_monkeyAce_MilitaryJet
 *   Tier 4  : tower_monkeyAce_militaryJetWithMonkey
 */
class MonkeyAce : public Tower {
public:
    MonkeyAce() = default;
    ~MonkeyAce() override = default;

    std::string getName()            const override { return GameConfig::instance().getString("towers.monkey_ace.name", "Monkey Ace"); }
    int         getCost()            const override { return GameConfig::instance().scaledCost(950); }
    float       getRange()           const override { return 0.0f; }
    float       getAttackSpeed()     const override;
    std::string getPlaceAssetDir()   const override { return "MonkeyAce"; }
    int         getPlaceFrameCount() const override { return GameConfig::instance().getInt("towers.monkey_ace.place_frame_count", 5); }
    bool        requiresLand()       const override { return false; }
    float       getDrawSize()        const override { return GameConfig::instance().getFloat("towers.monkey_ace.draw_size", 120.0f); }

    int         getMaxUpgrades()                const override { return 4; }
    std::string getUpgradeName(int tier)        const override;
    int         getUpgradeCost(int tier)        const override;
    std::string getUpgradeDescription(int tier) const override;
    void        applyUpgrade(int newLevel)            override;

    void loadAssets() override;
    void draw(sf::RenderWindow& window) const override;
    void drawPlacementPreview(sf::RenderWindow& window, sf::Vector2f pos, bool validPlacement) const override;

protected:
    void attackLoop() override;

private:
    std::atomic<bool>  _pineappleExpress{false};
    std::atomic<int>   _dartCount{8};           // default volley size
    std::atomic<bool>  _rapidFire{false};       // tier 3: 2x attack rate

    sf::Texture _coolerTex;     // tiers 1-2
    sf::Texture _jetTex;        // tier 3
    sf::Texture _jetMonkeyTex;  // tier 4
    bool        _extraAssetsLoaded = false;

    sf::Vector2f _homePos{0, 0};
    float        _pathT = 0.0f;
    float        _pineappleTimer = 0.0f;
};
