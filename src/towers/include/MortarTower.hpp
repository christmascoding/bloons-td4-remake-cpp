#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <atomic>
#include <SFML/Graphics.hpp>

/**
 * @class MortarTower
 * @brief Fires mortar shells at a fixed player-selected map position.
 *
 * Upgrades (Easy costs):
 *   1 – Greater Accuracy  $170  – firing spread reduced to ±5px
 *   2 – Rapid Reload      $215  – fires twice as fast
 *   3 – Bloon Buster      $680  – blast radius doubled
 *   4 – Mortar Battery    $1700 – fires 3 shells per shot
 *
 * Visuals:
 *   Tiers 0-1: default MortarTower
 *   Tier  2  : assets/Misc/towers_mortar_red/1.png
 *   Tier  3  : same
 *   Tier  4  : assets/Misc/towers_mortar_triple/1.png
 */
class MortarTower : public Tower {
public:
    MortarTower() = default;
    ~MortarTower() override = default;

    std::string getName()            const override { return GameConfig::instance().getString("towers.mortar_tower.name", "Mortar Tower"); }
    bool        supportsTargetMode() const override { return false; }
    bool        supportsManualAim()  const override { return true; }
    int         getCost()            const override { return GameConfig::instance().scaledCost(750); }
    float       getRange()           const override { return GameConfig::instance().getFloat("towers.mortar_tower.range", 200.0f); }
    float       getAttackSpeed()     const override;
    std::string getPlaceAssetDir()   const override { return "MortarTower"; }
    int         getPlaceFrameCount() const override { return GameConfig::instance().getInt("towers.mortar_tower.place_frame_count", 5); }

    int         getMaxUpgrades()                const override { return 4; }
    std::string getUpgradeName(int tier)        const override;
    int         getUpgradeCost(int tier)        const override;
    std::string getUpgradeDescription(int tier) const override;
    void        applyUpgrade(int newLevel)            override;

    void loadAssets() override;
    void draw(sf::RenderWindow& window) const override;

    void         setTargetPos(sf::Vector2f pos) { _targetPos = pos; _hasTarget = true; }
    bool         hasTarget()    const { return _hasTarget; }
    sf::Vector2f getTargetPos() const { return _targetPos; }

protected:
    void attackLoop() override;

private:
    sf::Vector2f       _targetPos{0, 0};
    std::atomic<bool>  _hasTarget{false};

    std::atomic<float> _spreadPx{135.f};      // random target offset (px) — reduced to 15 with tier-1 upgrade
    std::atomic<bool>  _rapidReload{false};
    std::atomic<bool>  _bloonBuster{false};
    std::atomic<bool>  _battery{false};

    sf::Texture _redTex;
    sf::Texture _tripleTex;
    bool        _extraAssetsLoaded = false;
};
