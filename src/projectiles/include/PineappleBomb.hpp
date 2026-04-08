#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"
#include <vector>

/**
 * @class PineappleBomb
 * @brief A pineapple dropped by the Monkey Ace that explodes after 3 seconds.
 *
 * Appears at the drop position immediately, then waits 3 seconds before
 * triggering an AoE explosion (reusing Bomb explosion frames).
 * Asset: assets/Misc/weapon_pineappleBomb/1.png
 */
class PineappleBomb : public Projectile {
public:
    PineappleBomb() = default;
    ~PineappleBomb() override = default;

    int         getDamage()    const override { return GameConfig::instance().getInt("projectiles.pineapple.damage", 3); }
    float       getSpeed()     const override { return 0.f; }
    float       getMaxTravel() const override { return 0.f; }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString(
            "projectiles.pineapple.asset_path",
            "assets/Misc/weapon_pineappleBomb/1.png");
    }
    std::string getTypeName()  const override { return "PineappleBomb"; }

    int getLayerPenetration() const override { return 1; }  // pineapple blast pops 1 extra layer

    float getExplosionRadius() const {
        return GameConfig::instance().getFloat("projectiles.pineapple.hit_radius", 60.f);
    }

    /// Drop the pineapple at `dropPos` immediately (no flight).
    void dropAt(sf::Vector2f dropPos);

    void loadAssets() override;
    void draw(sf::RenderWindow& window) const override;

protected:
    void flightLoop() override;

private:
    std::vector<sf::Texture> _explosionFrames;
    std::atomic<int>  _currentFrame{0};
    std::atomic<bool> _exploding{false};

    static constexpr float FUSE_DURATION  = 3.0f;
    static constexpr float FRAME_DURATION = 0.05f;
};
