#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <mutex>

/**
 * @class Bloon
 * @brief Abstract base class for all bloon types
 *
 * Each bloon runs its own movement thread that advances it along a series
 * of waypoints.  The main (render) thread can safely read position and
 * sprite data through the public API — all shared state is protected by
 * a mutex.
 *
 * Subclasses must implement:
 *   - getTypeName()   — e.g. "Red", "Blue"
 *   - getMaxHp()      — starting hit-points
 *   - getSpeed()      — pixels per second (in map-image space)
 *   - getAssetFolder() — e.g. "Bloon_1"
 */
class Bloon {
public:
    Bloon();
    virtual ~Bloon();

    // --- identity (override in subclasses) ---
    virtual std::string getTypeName() const = 0;
    virtual int getRank() const = 0;  // 0=Red, 1=Blue, …, 10=MOAB
    virtual int getMaxHp() const = 0;
    virtual float getSpeed() const = 0;              // px/s in map coords
    virtual std::string getAssetFolder() const = 0;  // e.g. "Bloon_1"
    virtual int getFrameCount() const { return 6; }
    virtual int getReward() const = 0;  // gold awarded on pop

    // --- lifecycle ---

    /// Load textures for this bloon type (call from main thread before spawn)
    void loadAssets();

    /// Start the movement thread.  `waypoints` are in **window** coordinates.
    void spawn(const std::vector<sf::Vector2f>& waypoints, float scaleFactor);

    /**
     * @brief Spawn a child bloon at a specific position along the path.
     *
     * Used when a higher-rank bloon is popped and spawns children.
     * The child starts at `startPos` and heads toward `waypoints[startWpIndex]`.
     */
    void spawnAt(const std::vector<sf::Vector2f>& waypoints, float scaleFactor, sf::Vector2f startPos,
                 size_t startWpIndex);

    /// Ask the movement thread to stop.
    void kill();

    /// Block until the movement thread has exited.
    void join();

    // --- queries (thread-safe) ---

    /// Current interpolated position in window coords.
    sf::Vector2f getPosition() const;

    /// Has the bloon reached the last waypoint and despawned?
    bool isFinished() const { return _finished.load(); }

    /// Is the bloon still alive (HP > 0)?
    bool isAlive() const { return _alive.load(); }

    /// Current hit-points.
    int getHp() const;

    /// Waypoint index the bloon is currently heading toward (for child spawning).
    size_t getCurrentWaypointIndex() const;

    /// Apply damage.  Returns remaining HP.
    /// layerPenetration: how many bloon ranks the killing blow skips when spawning children.
    int takeDamage(int amount, int layerPenetration = 0);

    /// Freeze the bloon for `duration` seconds — stops movement, no damage.
    void freeze(float duration);

    /// Is the bloon currently frozen?
    bool isFrozen() const;

    /// Slow the bloon to `factor` of its normal speed for `duration` seconds.
    /// Has no effect if the bloon is not slowable (e.g. Ceramic).
    void slow(float factor, float duration);

    /// Is the bloon currently slowed?
    bool isSlowed() const;

    /// Is the death pop animation currently active?
    bool isPopping() const;

    /// Has the death pop animation fully finished?
    bool isPopAnimationDone() const;

    /// Current speed multiplier from glue (1.0 if not slowed).
    float getSlowFactor() const;

    /// Seconds remaining on the active slow effect (0 if not slowed).
    float getSlowRemainingSeconds() const;

    /// How many extra bloon ranks to skip when spawning children on death.
    /// Set by the killing projectile's layer penetration value.
    int getChildRankReduction() const;

    /// Whether this bloon type can be slowed by glue. Ceramic returns false.
    virtual bool isSlowable() const { return true; }

    /// Push the bloon backward along its path by `distance` pixels.
    void pushBack(float distance);

    /// Remove any active glue slow effect.
    void clearSlow();

    /// Remove any active freeze effect (thaw the bloon).
    void clearFreeze();

    // --- rendering (call from main/render thread) ---

    /// Draw the bloon at its current position.
    void draw(sf::RenderWindow& window);

private:
    void movementLoop();

    // Shared state guarded by _mutex
    mutable std::mutex _mutex;
    sf::Vector2f _position{0, 0};
    int _hp = 0;
    size_t _currentWpIndex = 1;  // waypoint bloon is heading toward

    // Movement data (written once before thread starts, then read-only in thread)
    std::vector<sf::Vector2f> _waypoints;
    float _scaleFactor = 1.0f;  // ratio: window-px / map-px (for speed scaling)

    // Thread control
    std::thread _thread;
    std::atomic<bool> _alive{false};
    std::atomic<bool> _finished{false};
    std::atomic<bool> _stopRequested{false};

    // Freeze state — stores expiry as nanoseconds since steady_clock epoch (0 = not frozen)
    std::atomic<long long> _frozenUntilNs{0};

    // Slow state — expiry timestamp and factor (encoded as int: factor * 1000)
    std::atomic<long long> _slowedUntilNs{0};
    std::atomic<int> _slowFactorPpt{1000};  // parts-per-thousand; 500 = 50% speed

    // How many bloon ranks to skip when spawning children (set by the killing blow)
    int _childRankReduction = 0;  // guarded by _mutex

    // Death pop animation timing (nanoseconds since steady_clock epoch)
    std::atomic<long long> _popStartNs{0};
    std::atomic<long long> _popUntilNs{0};

    // Textures (loaded once, read-only after loadAssets)
    std::vector<sf::Texture> _frames;
};
