#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"
#include <vector>

class BloonManager;

/**
 * @class BoomerangProjectile
 * @brief A boomerang that flies in a curved (parabolic) arc and returns
 *
 * The boomerang travels outward toward the target position, curves in a
 * parabolic arc, then comes back to the tower that threw it.  It deals
 * damage to any bloon it passes through during both the outward and
 * return legs.  The sprite rotates continuously to simulate the classic
 * spinning boomerang look, cycling through 25 animation frames.
 *
 * Config section: [projectiles.boomerang]
 */
class BoomerangProjectile : public Projectile {
public:
    BoomerangProjectile() = default;
    ~BoomerangProjectile() override = default;

    // --- Projectile interface ---
    int getDamage() const override { return GameConfig::instance().getInt("projectiles.boomerang.damage", 1); }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.boomerang.speed", 400.0f); }
    int getPierceCount() const override {
        if (_pierceOverride > 0)
            return _pierceOverride;
        return GameConfig::instance().getInt("projectiles.boomerang.pierce", 1);
    }
    float getDrawSize() const override { return GameConfig::instance().getFloat("projectiles.boomerang.draw_size", 35.0f); }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.boomerang.asset_path",
                                                "assets/Misc/weapon_boomerang/1.png");
    }
    std::string getTypeName() const override { return "Boomerang"; }

    // --- boomerang-specific ---

    /// Load animation frames — virtual so subclasses can load a different asset.
    virtual void loadAnimFrames();

    /**
     * @brief Launch the boomerang along a curved arc.
     * @param from       Starting position (tower location)
     * @param targetPos  World position to fly toward
     * @param angleDeg   Angle from tower to target (degrees)
     * @param origin     Tower position — the boomerang returns here
     */
    void launchBoomerang(sf::Vector2f from, sf::Vector2f targetPos, float angleDeg, sf::Vector2f origin);

    /// Give the projectile access to the bloon manager for pierce detection.
    void setBloonManager(BloonManager* bm) { _bloonManager = bm; }

    /// Enable Sonic Boom — allows hitting frozen bloons.
    void setSonicBoom(bool v) { _sonicBoom = v; }
    /// Override pierce for tower upgrades.
    void setPierceOverride(int p) { _pierceOverride = p; }
    /// Render and collide using only frame 1 instead of cycling the full animation strip.
    void setSingleFrameMode(bool enabled) { _singleFrameMode = enabled; }
    bool canHitFrozen() const override { return _sonicBoom; }

    /// Custom draw with spinning animation.
    void draw(sf::RenderWindow& window) const override;

protected:
    /// Curved flight path + return (runs in child thread).
    void flightLoop() override;

    BloonManager* _bloonManager = nullptr;

    // Animation frames
    std::vector<sf::Texture> _animFrames;
    int _frameCount = 0;
    int _currentFrame = 0;
    std::vector<sf::Vector2f> _frameHitOffsets;
    std::vector<float> _frameHitRadii;

    // Flight path parameters
    sf::Vector2f _origin{0, 0};      // tower position (return destination)
    sf::Vector2f _pathAnchor{0, 0};  // sprite anchor so frame-0 hit point starts at _origin
    sf::Vector2f _targetPos{0, 0};   // the point we fly toward
    float _launchAngle = 0.0f;       // radians

    float _flightDuration = 0.6f;
    sf::Vector2f _lastHitPoint{0.0f, 0.0f};
    bool _sonicBoom = false;
    int _pierceOverride = -1;
    bool _singleFrameMode = false;

    /// The detection radius used for hitting bloons in transit
    float getHitRadius() const { return GameConfig::instance().getFloat("projectiles.boomerang.hit_radius", 14.0f); }

    float getAnimDuration() const {
        return GameConfig::instance().getFloat("projectiles.boomerang.anim_duration", 0.6f);
    }
};
