#pragma once

#include "Missile.hpp"
#include "BloonManager.hpp"

/**
 * @class MoabMissile
 * @brief MOAB Mauler missile – deals 10× damage to MOAB-class bloons (rank ≥ 10).
 *
 * Inherits Missile flight/explosion behaviour.  onExplosion() adds 9 extra
 * damage hits to any MOAB-class bloons within the explosion radius.
 * Asset: assets/Misc/projectile_bombTower_MOABRocket/1.png
 */
class MoabMissile : public Missile {
public:
    MoabMissile() = default;
    ~MoabMissile() override = default;

    std::string getTypeName()      const override { return "MoabMissile"; }
    int getLayerPenetration()      const override { return 3; }  // MOAB Mauler punches 3 extra layers
    std::string getAssetPath() const override {
        return GameConfig::instance().getString("projectiles.moab_missile.asset_path",
                                                "assets/Misc/projectile_bombTower_MOABRocket/1.png");
    }
    float getDrawSize() const override {
        return GameConfig::instance().getFloat("projectiles.moab_missile.draw_size", 26.f);
    }

protected:
    int getAoeDamageMultiplier() const override { return 3; }

    /// Apply 9 additional damage ticks to MOAB-class bloons in the explosion radius.
    void onExplosion(sf::Vector2f pos) override {
        if (!_bloonManager) return;
        auto nearby = _bloonManager->getBloonsInRange(pos, getExplosionRadius());
        for (auto& b : nearby) {
            if (b && b->isAlive() && b->getRank() >= 10)
                b->takeDamage(getDamage() * 9, getLayerPenetration());
        }
    }
};
