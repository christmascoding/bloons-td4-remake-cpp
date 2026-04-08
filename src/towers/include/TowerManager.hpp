#pragma once

#include <functional>
#include "Tower.hpp"
#include "DartMonkey.hpp"
#include "TackShooter.hpp"
#include "BoomerangMonkey.hpp"
#include "BombTower.hpp"
#include "IceTower.hpp"
#include "MortarTower.hpp"
#include "MonkeyAce.hpp"
#include "SpikeFactory.hpp"
#include "SuperMonkey.hpp"
#include "BananaFarm.hpp"
#include "GlueGunner.hpp"
#include "DartlingGun.hpp"
#include "MonkeyBuccaneer.hpp"
#include "MonkeyBeacon.hpp"
#include "MonkeyApprentice.hpp"
#include "Map.hpp"
#include "GameConfig.hpp"
#include <vector>
#include <memory>
#include <mutex>

// Forward declarations
class BloonManager;
class ProjectileManager;

/**
 * @class TowerManager
 * @brief Owns all placed towers.  Handles placement, drawing, and cleanup.
 *
 * Thread safety: the manager is accessed by the render thread (draw)
 * and the logic thread (placeTower / update).  A mutex protects the
 * tower list.
 */
class TowerManager {
public:
    TowerManager() = default;
    ~TowerManager();

    /// Set game system references that towers need for target acquisition / shooting.
    void setBloonManager(BloonManager* bm) { _bloonManager = bm; }
    void setProjectileManager(ProjectileManager* pm) { _projectileManager = pm; }

    /// Set the path waypoints (window coords) so path-aware towers can use them.
    void setPathWaypoints(const std::vector<sf::Vector2f>& wp) { _pathWaypoints = wp; }

    /// Notify all towers whether a round is currently in progress.
    void setRoundActive(bool active);

    /// Forward the player's mouse-cursor position to every placed tower.
    void feedMousePosition(sf::Vector2f pos);

    /// Create a tower factory-style from a catalogue index.
    /// Returns a unique_ptr ready for placement preview.
    static std::unique_ptr<Tower> createTower(int catalogueIndex);

    /**
     * @brief Try to place a tower at `pos`.
     *
     * Checks:
     *  - Position is on valid land (via Map)
     *  - No overlap with existing towers (minimum spacing)
     *
     * If valid, the tower is placed and its child thread starts.
     * Pass skipValidation=true when restoring from a save file.
     *
     * @return true if placed successfully, false otherwise.
     */
    bool placeTower(std::unique_ptr<Tower> tower, sf::Vector2f pos, const Map& map, bool skipValidation = false);

    /// Iterate over all placed towers (thread-safe read-only access).
    /// Useful for serialisation (save/load).
    void forEachTower(const std::function<void(const Tower&)>& fn) const;

    /// Draw all placed towers (render thread).
    void draw(sf::RenderWindow& window) const;

    /// Draw crosshairs at each placed MortarTower's current target position.
    void drawMortarTargets(sf::RenderWindow& window) const;

    /// Kill all tower threads and clear the list.
    void clear();

    /// Number of placed towers.
    int count() const;

    /// Check minimum spacing – is `pos` far enough from every existing tower?
    bool hasSpaceAt(sf::Vector2f pos, float minDist = -1.0f) const;

    /**
     * @brief Return a raw pointer to the tower whose centre is within `radius`
     *        pixels of `pos`, or nullptr if none.
     */
    Tower* getTowerAt(sf::Vector2f pos, float radius = 30.0f) const;

    /**
     * @brief Kill, join, and remove the tower identified by raw pointer.
     * @return The tower's sell value (60 % of total investment), or 0 if not found.
     */
    int removeTower(Tower* ptr);

    /// Apply range-buff multipliers from placed MonkeyBeacons to all other towers.
    void applyBeaconEffects();

    /// Sum up getIncomePerRound() for every placed BananaFarm.
    int collectBananaIncome() const;

private:
    mutable std::mutex _mutex;
    std::vector<std::unique_ptr<Tower>> _towers;

    BloonManager* _bloonManager = nullptr;
    ProjectileManager* _projectileManager = nullptr;

    bool _roundActive = false;  // mirrors the last setRoundActive() call

    std::vector<sf::Vector2f> _pathWaypoints;

    static constexpr float MIN_TOWER_SPACING = 30.0f;
};
