#include "MonkeyBeacon.hpp"
#include "GameConfig.hpp"
#include <chrono>

// The Beacon does not attack — it is a passive support tower.
// Range-buff application is handled by TowerManager::applyBeaconEffects(),
// called each frame from GameState::update().
void MonkeyBeacon::attackLoop() {
    while (!_stopRequested.load() && _active.load()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
