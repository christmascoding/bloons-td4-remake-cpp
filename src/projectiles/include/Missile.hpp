#pragma once

#include "Projectile.hpp"
#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <vector>

/**
 * @class Missile
 * @brief Homing rocket fired by the Missile Launcher upgrade of BombTower.
 *
 * Flies toward the target bloon (homing), explodes on impact (AoE) and plays
 * a 15-frame explosion animation before finishing.
 * Asset: assets/Misc/projectile_BombTower_Rocket/1.png
 * Explosion frames: assets/Projectiles/Bomb/1-15.png (reused)
 */
class Missile : public Projectile {
public:
    Missile() = default;
    ~Missile() override = default;

    int getDamage() const override { return GameConfig::instance().getInt("projectiles.missile.damage", 2); }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.missile.speed", 500.f); }
    float getMaxTravel() const override {
        return GameConfig::instance().getFloat("projectiles.missile.max_travel", 700.f);
    }
    int getPierceCount() const override { return 1; }  // explode on first hit
    float getDrawSize() const override {
        return GameConfig::instance().getFloat("projectiles.missile.draw_size", 22.f);
    }
    float getExplosionRadius() const {
        return GameConfig::instance().getFloat("projectiles.missile.hit_radius", 38.f);
    }
    float getHitRadius() const override { return 10.f; }
    bool  isHoming()           const override { return true; }
    int   getLayerPenetration() const override { return 2; }  // rocket punch through 2 extra layers
    std::string getTypeName() const override { return "Missile"; }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.missile.asset_path",
                                                "assets/Misc/projectile_BombTower_Rocket/1.png");
    }

    void loadAssets() override;
    void draw(sf::RenderWindow& window) const override;

protected:
    void flightLoop() override;

    /// Multiplier applied to damageAllInRadius on explosion. Override in subclasses.
    virtual int getAoeDamageMultiplier() const { return 2; }

    /// Override in subclasses to apply bonus damage on explosion (e.g. MOAB bonus).
    virtual void onExplosion(sf::Vector2f /*pos*/) {}

    std::vector<sf::Texture> _explosionFrames;
    std::atomic<int>  _currentFrame{0};
    std::atomic<bool> _exploding{false};

    static constexpr float FRAME_DURATION = 0.05f;
    static constexpr float HIT_DIST = 10.0f;
};
