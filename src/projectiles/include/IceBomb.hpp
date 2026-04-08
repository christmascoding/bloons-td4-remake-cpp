#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"
#include <vector>

/**
 * @class IceBomb
 * @brief Projectile fired by the Ice Tower
 *
 * Travels to target and freezes all bloons in a radius on impact.
 * Deals no damage. Plays the IceBomb explosion animation (11 frames).
 * All parameters are read from config.ini [projectiles.ice_bomb].
 */
class IceBomb : public Projectile {
public:
    IceBomb() = default;
    ~IceBomb() override = default;

    int getDamage() const override { return 0; }
    float getSpeed() const override { return GameConfig::instance().getFloat("projectiles.ice_bomb.speed", 250.0f); }
    float getMaxTravel() const override {
        return GameConfig::instance().getFloat("projectiles.ice_bomb.max_travel", 400.0f);
    }
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.ice_bomb.asset_path", "assets/Projectiles/IceBomb/1.png");
    }
    std::string getTypeName() const override { return "IceBomb"; }

    float getFreezeRadius() const {
        return GameConfig::instance().getFloat("projectiles.ice_bomb.freeze_radius", 60.0f);
    }
    float getFreezeDuration() const {
        return GameConfig::instance().getFloat("projectiles.ice_bomb.freeze_duration", 2.0f);
    }

    void loadAssets() override;
    void draw(sf::RenderWindow& window) const override;

protected:
    void flightLoop() override;

private:
    std::vector<sf::Texture> _frames;  // all 11 IceBomb frames
    std::atomic<int> _currentFrame{0};
    std::atomic<bool> _exploding{false};
    static constexpr float FRAME_DURATION = 0.06f;
};
