#include "SpikeBall.hpp"

int SpikeBall::getDamage() const {
    return GameConfig::instance().getInt("projectiles.spikeball.damage", 1);
}

float SpikeBall::getSpeed() const {
    return GameConfig::instance().getFloat("projectiles.spikeball.speed", 250.0f);
}

float SpikeBall::getMaxTravel() const {
    if (_large) {
        return GameConfig::instance().getFloat("projectiles.spikeball_large.max_travel", 700.0f);
    }
    // Small Spike-O-Pult ball rolls until it leaves the map (~2500px covers any layout).
    return GameConfig::instance().getFloat("projectiles.spikeball.max_travel", 2500.0f);
}

std::string SpikeBall::getAssetPath() const {
    if (_large) {
        return GameConfig::instance().getString("projectiles.spikeball_large.asset_path",
                                                "assets/Misc/weapon_spikeball_larger/1.png");
    }
    return GameConfig::instance().getString("projectiles.spikeball.asset_path", "assets/Misc/weapon_spikeball/1.png");
}

int SpikeBall::getPierceCount() const {
    return 9999;  // spike balls tear through everything — infinite pierce
}

float SpikeBall::getDrawSize() const {
    if (_large) {
        return GameConfig::instance().getFloat("projectiles.spikeball_large.draw_size", 18.0f);
    }
    return GameConfig::instance().getFloat("projectiles.spikeball.draw_size", 14.0f);
}

float SpikeBall::getHitRadius() const {
    // Full draw size as radius — the spike graphics are large and should
    // generously catch bloons they visually overlap.
    return getDrawSize() * 1.0f;
}
