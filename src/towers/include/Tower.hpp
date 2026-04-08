#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <mutex>
#include <functional>

// Forward declarations — avoid circular includes
class BloonManager;
class ProjectileManager;

/// Targeting priority for a placed tower's attack loop.
enum class TargetMode : int {
    First = 0,   ///< Furthest along the path (default)
    Last = 1,    ///< Least far along the path
    Strong = 2,  ///< Highest current HP in range
    Weak = 3     ///< Lowest current HP in range
};

/**
 * @class Tower
 * @brief Abstract base class for all tower types
 *
 * Every placed tower runs its own **child thread** that handles
 * target acquisition and attack timing.  The render thread reads
 * position / sprite data through draw(); all shared state is
 * protected by a mutex.
 *
 * Subclasses must implement:
 *   - getName()           e.g. "Dart Monkey"
 *   - getCost()           purchase price
 *   - getRange()          attack radius in window-pixels
 *   - getAttackSpeed()    seconds between shots
 *   - getPlaceAssetDir()  folder name under assets/Towers/place_graphics/
 *   - getPlaceFrameCount() number of PNG frames (usually 5)
 */
class Tower {
public:
    Tower();
    virtual ~Tower();

    // --- identity (override in subclasses) ---
    virtual std::string getName() const = 0;
    virtual int getCost() const = 0;
    virtual float getRange() const = 0;                // window-px
    virtual float getAttackSpeed() const = 0;          // seconds between shots
    virtual std::string getPlaceAssetDir() const = 0;  // e.g. "DartMonkey"
    virtual int getPlaceFrameCount() const { return 5; }
    /// If false, the tower can be placed on water/track (e.g. Monkey Ace).
    virtual bool requiresLand() const { return true; }
    /// If true, the tower must be placed on water (e.g. Monkey Buccaneer).
    virtual bool requiresWater() const { return false; }
    /// Desired draw height in virtual pixels (scaled by display.scale_factor).
    virtual float getDrawSize() const { return 50.0f; }
    /// Rotation offset added on top of _rotationDeg in draw().
    /// 90° for towers that face right in their sprite and track targets;
    /// 0° for static structures whose sprite is already upright.
    virtual float getRotationOffset() const { return 90.0f; }

    // --- upgrade system (override in subclasses) ---

    /// Whether this tower supports bloon targeting modes (First/Last/Strong/Weak).
    /// Override to return false for player-aimed towers (DartlingGun, MortarTower).
    virtual bool supportsTargetMode() const { return true; }

    /// Whether this tower has a manual aim position set via the upgrade menu.
    /// Override to return true for MortarTower.
    virtual bool supportsManualAim() const { return false; }

    /// Number of purchasable upgrade tiers (0 = not upgradeable).
    virtual int getMaxUpgrades() const { return 0; }
    /// Display name for upgrade tier (1-based).
    virtual std::string getUpgradeName(int tier) const {
        (void)tier;
        return "";
    }
    /// Gold cost for upgrade tier (1-based).
    virtual int getUpgradeCost(int tier) const {
        (void)tier;
        return 0;
    }
    /// One-line description shown in the upgrade HUD.
    virtual std::string getUpgradeDescription(int tier) const {
        (void)tier;
        return "";
    }
    /// Apply the effect of reaching `newLevel`. Called from the logic thread.
    virtual void applyUpgrade(int newLevel) { (void)newLevel; }

    // --- upgrade state accessors ---
    int getUpgradeLevel() const { return _upgradeLevel.load(); }
    int getPopCount() const { return _popCount.load(); }
    void addPopCount(int n) { _popCount.fetch_add(n); }
    int getTotalSpent() const { return _totalSpent.load(); }
    void addSpent(int n) { _totalSpent.fetch_add(n); }
    /// Sell value = 60 % of total investment.
    int getSellValue() const { return static_cast<int>(_totalSpent.load() * 0.6f); }

    // --- catalogue index (set by TowerManager::createTower, used for save/load) ---
    int getCatalogueIndex() const { return _catalogueIndex; }
    void setCatalogueIndex(int i) { _catalogueIndex = i; }

    // --- targeting mode ---
    TargetMode getTargetMode() const { return static_cast<TargetMode>(_targetModeInt.load()); }
    void setTargetMode(TargetMode m) { _targetModeInt.store(static_cast<int>(m)); }

    // --- lifecycle ---

    /// Load the tower's visual sprites from disk (call before place).
    /// Virtual so subclasses can load additional assets (overlays, alt sprites).
    virtual void loadAssets();

    /// Place the tower at `pos` (window coords) and start its child thread.
    void place(sf::Vector2f pos);

    /// Ask the child thread to stop.
    void kill();

    /// Block until the child thread has exited.
    void join();

    /// Is the tower's child thread running?
    bool isActive() const { return _active.load(); }

    // --- range buff (applied externally by TowerManager/Beacon) ---

    /// Effective range = getRange() × multiplier (default 1.0 = unbuffed).
    float getEffectiveRange() const { return getRange() * _rangeMultiplier.load(); }

    /// Set by TowerManager each frame based on nearby Monkey Beacons.
    void setRangeMultiplier(float m) { _rangeMultiplier.store(m); }

    // --- game system references (set before place()) ---

    /// Give the tower access to the bloon list for target acquisition.
    void setBloonManager(BloonManager* bm) { _bloonManager = bm; }

    /// Give the tower access to the projectile manager for spawning shots.
    void setProjectileManager(ProjectileManager* pm) { _projectileManager = pm; }

    /// Tell the tower whether a round is currently in progress.
    void setRoundActive(bool active) { _roundActive.store(active); }

    /// Update the player's mouse-cursor aim point (mouse-controlled towers only).
    void setMouseTarget(sf::Vector2f pos) {
        std::lock_guard<std::mutex> lock(_mutex);
        _mouseTarget = pos;
    }
    sf::Vector2f getMouseTarget() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _mouseTarget;
    }

    // --- queries (thread-safe) ---
    sf::Vector2f getPosition() const;

    /// Current rotation in degrees (0 = right, 90 = down). Thread-safe.
    float getRotation() const;

    // --- rendering (main / render thread) ---

    /// Draw the tower sprite at its placed position.
    /// Virtual so subclasses can draw overlays (arrows, alternate sprites).
    virtual void draw(sf::RenderWindow& window) const;

    /// Draw the range circle (used during placement preview and optionally in-game).
    void drawRange(sf::RenderWindow& window) const;

    /// Draw a "ghost" preview at `pos`, with green/red tint for valid/invalid.
    virtual void drawPlacementPreview(sf::RenderWindow& window, sf::Vector2f pos, bool validPlacement) const;

    // --- attack radius texture (shared) ---
    static void loadRangeOverlay();

protected:
    /// Override to implement custom attack logic (runs in child thread).
    virtual void attackLoop();

    // Shared state guarded by _mutex
    mutable std::mutex _mutex;
    sf::Vector2f _position{0, 0};
    float _rotationDeg = 0.0f;  // tower facing direction
    float _attackTimer = 0.0f;
    sf::Vector2f _mouseTarget{0, 0};  // player cursor aim point (mouse-controlled towers)

    // Range multiplier — set by TowerManager when a Beacon is in range
    std::atomic<float> _rangeMultiplier{1.0f};

    // Game system pointers (set once before thread starts, then read-only)
    BloonManager* _bloonManager = nullptr;
    ProjectileManager* _projectileManager = nullptr;

    // Thread control
    std::thread _thread;
    std::atomic<bool> _active{false};
    std::atomic<bool> _stopRequested{false};
    std::atomic<bool> _roundActive{false};  // true while a wave is in progress

    // Sprites (loaded once, read-only after loadAssets)
    std::vector<sf::Texture> _placeFrames;  // upgrade tiers / idle sprite
    bool _assetsLoaded = false;

    // Upgrade / targeting state  (atomic — written by logic thread, read by attack thread)
    std::atomic<int> _upgradeLevel{0};
    std::atomic<int> _popCount{0};
    std::atomic<int> _totalSpent{0};
    std::atomic<int> _targetModeInt{0};  // cast to/from TargetMode

    // Catalogue index stored at construction time (for save/load)
    int _catalogueIndex = -1;

    // Range overlay (shared across all towers)
    static sf::Texture _rangeOverlayTex;
    static bool _rangeOverlayLoaded;
};
