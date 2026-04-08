#pragma once

#include "Tower.hpp"
#include "GameConfig.hpp"
#include <atomic>

/**
 * @class DartMonkey
 * @brief The basic Dart Monkey tower — 4 upgrade tiers
 *
 * Upgrade chain (BTD4):
 *   1. Piercing Darts  ($120) – darts pierce 2 bloons instead of 1
 *   2. Long Range Darts ($75) – +25 range
 *   3. Spike-O-Pult   ($255) – switches to a catapult shooting SpikeBalls (pierce 18),
 *                               attack speed -0.5 s slower than base
 *   4. Triple Shot     ($935) – shoots 3 SpikeBalls (pierce 48, larger) per throw
 *
 * Visual changes:
 *   - Tier 1: one upgrade arrow overlay on top-right of monkey sprite
 *   - Tier 2: two upgrade arrow overlays
 *   - Tier 3: full catapult sprite replaces monkey (assets/Misc/tower_dartmonkey_catapult_full/1.png)
 *   - Tier 4: triple catapult sprite  (assets/Misc/tower_dartmonkey_catapult_triple/1.png)
 */
class DartMonkey : public Tower {
public:
    DartMonkey() = default;
    ~DartMonkey() override = default;

    // --- identity ---
    std::string getName() const override {
        return GameConfig::instance().getString("towers.dart_monkey.name", "Dart Monkey");
    }
    int getCost() const override { return GameConfig::instance().getInt("towers.dart_monkey.cost", 215); }
    float getRange() const override;
    float getAttackSpeed() const override;
    std::string getPlaceAssetDir() const override {
        return GameConfig::instance().getString("towers.dart_monkey.place_asset_dir", "DartMonkey");
    }
    int getPlaceFrameCount() const override {
        return GameConfig::instance().getInt("towers.dart_monkey.place_frame_count", 5);
    }

    // --- upgrade interface ---
    int getMaxUpgrades() const override { return 4; }
    std::string getUpgradeName(int tier) const override;
    int getUpgradeCost(int tier) const override;
    std::string getUpgradeDescription(int tier) const override;
    void applyUpgrade(int newLevel) override;

    // --- lifecycle overrides (load extra assets) ---
    void loadAssets() override;
    void draw(sf::RenderWindow& window) const override;
    void drawPlacementPreview(sf::RenderWindow& window, sf::Vector2f pos, bool validPlacement) const override;

protected:
    void attackLoop() override;

private:
    // Upgrade bonus atomics (read by attack thread, written by logic thread)
    std::atomic<float> _extraRange{0.0f};
    std::atomic<int> _dartPierce{1};       ///< 1 = no pierce, 2 = Piercing Darts
    std::atomic<bool> _isCatapult{false};  ///< true from tier 3 onward
    std::atomic<bool> _isTriple{false};    ///< true from tier 4 onward

    // Extra textures (loaded once in loadAssets)
    sf::Texture _arrowOneTexture;
    sf::Texture _arrowTwoTexture;
    sf::Texture _catapultTexture;
    sf::Texture _tripleTexture;
    bool _extraAssetsLoaded = false;

    // Helper: draw the base monkey sprite with optional arrow overlays
    void drawMonkeyWithOverlays(sf::RenderWindow& window, sf::Vector2f pos, float rotDeg, int upgradeLevel) const;
};
