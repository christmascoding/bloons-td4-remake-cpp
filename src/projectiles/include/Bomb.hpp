#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"
#include <vector>

/**
 * @class Bomb
 * @brief An explosive projectile fired by the Bomb Tower
 *
 * Explodes on impact, dealing damage to all bloons in an AoE radius.
 * Uses assets/Projectiles/Bomb/ (animated explosion sequence 1.png - 15.png).
 * All parameters are read from config.ini [projectiles.bomb].
 */
class Bomb : public Projectile {
public:
    Bomb() = default;
    ~Bomb() override = default;

    int getDamage() const override { return GameConfig::instance().getInt("projectiles.bomb.damage", 3); }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.bomb.speed", 300.0f); }
    float getMaxTravel() const override {
        return GameConfig::instance().getFloat("projectiles.bomb.max_travel", 500.0f);
    }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.bomb.asset_path", "assets/Projectiles/Bomb/1.png");
    }
    std::string getTypeName() const override { return "Bomb"; }

    /// Get the AoE damage radius for explosion (uses override if set, otherwise config)
    float getExplosionRadius() const {
        return (_blastRadiusOverride > 0.f) ? _blastRadiusOverride
                                            : GameConfig::instance().getFloat("projectiles.bomb.hit_radius", 30.0f);
    }

    /// Override the explosion radius (e.g. for Bigger Bombs upgrade).
    void setBlastRadius(float r) { _blastRadiusOverride = r; }
    int getLayerPenetration() const override { return 1; }  // explosion pops 1 extra layer

    /// Load all bomb animation frames (1-15)
    void loadAssets() override;

    /// Draw the bomb, cycling through explosion frames on impact
    void draw(sf::RenderWindow& window) const override;

protected:
    /// Override to implement AoE explosion damage
    void flightLoop() override;

private:
    std::vector<sf::Texture> _explosionFrames;  // frames 1-15
    std::atomic<int> _currentFrame{0};          // current explosion frame (written by flight thread)
    std::atomic<bool> _exploding{false};        // true while playing explosion animation
    float _blastRadiusOverride = 0.f;           ///< 0 = use config value
    static constexpr float FRAME_DURATION = 0.05f;
};
