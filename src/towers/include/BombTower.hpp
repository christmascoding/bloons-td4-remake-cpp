#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <atomic>
#include <SFML/Graphics.hpp>

/**
 * @class BombTower
 * @brief Fires explosive bombs (or missiles at higher tiers).
 *
 * Upgrades (Easy costs):
 *   1 – Bigger Bombs     $340  – 1.5× explosion radius
 *   2 – Longer Range     $170  – +30 range
 *   3 – Missile Launcher $180  – fires Missiles, faster attack
 *   4 – MOAB Mauler      $765  – fires MoabMissiles (10× damage to MOABs)
 *
 * Visuals:
 *   Tiers 0-1: CannonTower sprite + upgrade arrow overlay
 *   Tier  2  : CannonTower + two-arrow overlay
 *   Tier  3  : assets/Misc/tower_BombTower_MissileLauncher/1.png
 *   Tier  4  : assets/Misc/tower_BombTower_MOABMauler/1.png
 */
class BombTower : public Tower {
public:
    BombTower() = default;
    ~BombTower() override = default;

    std::string getName() const override {
        return GameConfig::instance().getString("towers.bomb_tower.name", "Bomb Tower");
    }
    int getCost() const override { return GameConfig::instance().scaledCost(700); }
    float getRange() const override;
    float getAttackSpeed() const override;
    std::string getPlaceAssetDir() const override {
        return GameConfig::instance().getString("towers.bomb_tower.place_asset_dir", "CannonTower");
    }
    int getPlaceFrameCount() const override {
        return GameConfig::instance().getInt("towers.bomb_tower.place_frame_count", 5);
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
    std::atomic<float> _blastMultiplier{1.f};
    std::atomic<bool> _isMissile{false};
    std::atomic<bool> _isMoabMauler{false};

    sf::Texture _arrowOneTex;
    sf::Texture _arrowTwoTex;
    sf::Texture _missileLauncherTex;
    sf::Texture _moabMaulerTex;
    bool _extraAssetsLoaded = false;
};
