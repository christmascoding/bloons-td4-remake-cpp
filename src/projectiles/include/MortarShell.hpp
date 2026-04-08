#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"
#include <vector>

/**
 * @class MortarShell
 * @brief Projectile fired by the Mortar Tower toward a fixed map position.
 *
 * Unlike normal projectiles, a mortar shell flies to a player-selected map
 * coordinate — it does NOT track a bloon.  On arrival it plays the 15-frame
 * MortarHit explosion and deals AoE damage to all bloons within hit_radius.
 *
 * Use launchAt() instead of the base launch().
 */
class MortarShell : public Projectile {
public:
    MortarShell() = default;
    ~MortarShell() override = default;

    int getDamage() const override { return GameConfig::instance().getInt("projectiles.mortar_shell.damage", 3); }
    float getSpeed() const override {
        return GameConfig::instance().getFloat("projectiles.mortar_shell.speed", 500.0f);
    }
    float getMaxTravel() const override { return 9999.0f; }  // effectively infinite
    std::string getAssetPath() const override { return "assets/Projectiles/MortarHit/1.png"; }
    std::string getTypeName() const override { return "MortarShell"; }

    int getLayerPenetration() const override { return 1; }  // mortar blast pops 1 extra layer

    float getHitRadius() const {
        float base = GameConfig::instance().getFloat("projectiles.mortar_shell.hit_radius", 50.0f);
        return _blastRadiusMul > 0.f ? base * _blastRadiusMul : base;
    }
    void setBlastRadiusMultiplier(float mul) { _blastRadiusMul = mul; }

    /// Set a random positional spread in pixels (applied to target pos on launch).
    void setSpread(float spreadPx) { _spread = spreadPx; }

    /// Launch toward a fixed world position (no bloon target).
    void launchAt(sf::Vector2f from, sf::Vector2f targetPos);

    void loadAssets() override;
    void draw(sf::RenderWindow& window) const override;

protected:
    void flightLoop() override;

private:
    sf::Vector2f _fixedTarget{0, 0};
    float        _blastRadiusMul = 0.f;  // 0 = use config default
    float        _spread = 0.f;          // random positional spread radius (px)

    std::vector<sf::Texture> _hitFrames;  // MortarHit frames 1-15
    std::atomic<int> _currentFrame{0};
    std::atomic<bool> _exploding{false};

    static constexpr float FRAME_DURATION = 0.05f;
};
