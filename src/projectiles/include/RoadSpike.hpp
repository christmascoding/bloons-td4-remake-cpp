#pragma once

#include "Projectile.hpp"
#include "GameConfig.hpp"
#include <atomic>

class BloonManager;

/**
 * @class RoadSpike
 * @brief A static spike placed on the bloon path by the Spike Factory
 *
 * Unlike normal projectiles, road spikes do **not** fly.  They sit at a
 * fixed position and damage any bloon that walks over them.  Each spike
 * has its own hit-point pool (default 2); every bloon collision costs the
 * spike 1 HP.  When the spike's HP reaches 0, it vanishes.
 *
 * The spike's "flight loop" (really a collision loop) runs in its own
 * thread, scanning nearby bloons each tick.
 */
class RoadSpike : public Projectile {
public:
    RoadSpike() = default;
    ~RoadSpike() override = default;

    // --- Projectile interface ---
    int getDamage() const override { return GameConfig::instance().getInt("projectiles.road_spike.damage", 1); }
    float getSpeed() const override { return 0.0f; }  // stationary
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.road_spike.asset_path",
                                                "assets/Projectiles/RoadSpikes/1.png");
    }
    std::string getTypeName() const override { return "RoadSpike"; }

    // --- spike-specific ---

    /// Maximum HP of this spike (how many bloons it can hurt before vanishing).
    int getMaxSpikeHp() const { return GameConfig::instance().getInt("projectiles.road_spike.spike_hp", 2); }

    /**
     * @brief Place the spike at `pathPos`, animating it from `spawnPos`.
     * @param spawnPos  Factory position — where the spike starts flying from.
     * @param pathPos   Final resting position on the bloon path.
     */
    void placeAt(sf::Vector2f pathPos, sf::Vector2f spawnPos = {-1.f, -1.f});

    /// Give the spike access to the bloon manager for collision checks.
    void setBloonManager(BloonManager* bm) { _bloonManager = bm; }

    /// Override draw — spikes don't rotate like flying projectiles.
    void draw(sf::RenderWindow& window) const;

protected:
    /// Override: collision-check loop instead of flight.
    void flightLoop() override;

private:
    BloonManager* _bloonManager = nullptr;
    std::atomic<int> _spikeHp{2};

    // Animation state (set once in placeAt, read by draw/flightLoop)
    sf::Vector2f _spawnPos{-1.f, -1.f};     ///< Factory origin (-1,-1 = no animation)
    sf::Vector2f _pathPos{0.f, 0.f};        ///< Final resting position on path
    std::atomic<float> _animProgress{1.f};  ///< 0..1, eased; 1.f = arrived

    /// Detection radius — bloons closer than this are "stepping on" the spike.
    int getLayerPenetration() const override { return 1; }  // spike strips pop 1 extra layer

    float getDetectionRadius() const {
        return GameConfig::instance().getFloat("projectiles.road_spike.detection_radius", 18.0f);
    }
};
