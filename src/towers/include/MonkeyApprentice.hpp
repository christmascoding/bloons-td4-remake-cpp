#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <atomic>

/**
 * @class MonkeyApprentice
 * @brief Magic tower — fires a PlasmaOrb that pops bloons.
 *
 * Upgrades:
 *   1 - Intense Magic  : PlasmaOrb pierce 2 → 7
 *   2 - Fireball       : 1/3 chance to also fire a splash Fireball
 *   3 - Summon Whirlwind: 1/4 chance to summon a Whirlwind (pushes bloons back)
 *   4 - Tempest Tornado : Whirlwind upgrade — deals damage, higher bloon limit
 */
class MonkeyApprentice : public Tower {
public:
    MonkeyApprentice() = default;
    ~MonkeyApprentice() override = default;

    std::string getName() const override {
        return GameConfig::instance().getString("towers.monkey_apprentice.name", "Monkey Apprentice");
    }
    int getCost() const override { return GameConfig::instance().getInt("towers.monkey_apprentice.cost", 450); }
    float getRange() const override {
        return GameConfig::instance().getFloat("towers.monkey_apprentice.range", 120.0f);
    }
    float getAttackSpeed() const override {
        return GameConfig::instance().getFloat("towers.monkey_apprentice.attack_speed", 1.5f);
    }
    std::string getPlaceAssetDir() const override {
        return GameConfig::instance().getString("towers.monkey_apprentice.place_asset_dir", "MonkeyWizard");
    }
    int getPlaceFrameCount() const override {
        return GameConfig::instance().getInt("towers.monkey_apprentice.place_frame_count", 5);
    }

    // --- upgrade system ---
    int getMaxUpgrades() const override { return 4; }
    std::string getUpgradeName(int tier) const override;
    int getUpgradeCost(int tier) const override;
    std::string getUpgradeDescription(int tier) const override;
    void applyUpgrade(int newLevel) override;

protected:
    void attackLoop() override;

private:
    std::atomic<int> _orbPierce{2};
    std::atomic<bool> _hasFireball{false};
    std::atomic<bool> _hasWhirlwind{false};
    std::atomic<bool> _hasTempest{false};
};
