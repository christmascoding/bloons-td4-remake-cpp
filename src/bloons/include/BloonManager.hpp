#pragma once

#include "Bloon.hpp"
#include "RedBloon.hpp"
#include "BlueBloon.hpp"
#include "GreenBloon.hpp"
#include "YellowBloon.hpp"
#include "PinkBloon.hpp"
#include "BlackBloon.hpp"
#include "WhiteBloon.hpp"
#include "ZebraBloon.hpp"
#include "RainbowBloon.hpp"
#include "CeramicBloon.hpp"
#include "MoabBloon.hpp"
#include <vector>
#include <memory>
#include <mutex>

/**
 * @class BloonManager
 * @brief Owns all active bloons, handles spawning waves, and cleans up finished bloons
 *
 * Each bloon is a std::unique_ptr<Bloon>.  On spawn the bloon's own thread
 * is started via Bloon::spawn().  The manager periodically reaps finished
 * bloons and provides a draw() call that iterates the list safely.
 *
 * ### Wave system (HP-based scaling)
 * Each round's difficulty is determined by a total **HP budget**:
 *     budget = hp_linear * round + hp_quadratic * round²
 *
 * The budget is filled with bloons of increasing rank.  A new bloon rank
 * is unlocked every N rounds (configurable).  When a bloon is popped, it
 * spawns two children of the next lower rank at its current position.
 *
 * Effective HP per rank (recursive):
 *     ehp(0) = hp(0)
 *     ehp(n) = hp(n) + 2 · ehp(n-1)
 */
class BloonManager {
public:
    /// Maximum bloon rank (MOAB = 10)
    static constexpr int MAX_RANK = 10;

    BloonManager() = default;
    ~BloonManager();

    /// Pre-load shared textures for each bloon type (call once at init).
    void loadAssets();

    /// Set the waypoints (in window coordinates) and scale factor.
    void setPath(const std::vector<sf::Vector2f>& waypoints, float scaleFactor);

    // ---- factory ----

    /// Create a bloon by rank (0 = Red, 1 = Blue, …, 10 = MOAB).
    static std::shared_ptr<Bloon> createByRank(int rank);

    /// Recursive effective HP for a given rank (includes children).
    static int effectiveHpForRank(int rank);

    /// Generate the bloon composition (list of ranks) for the given round.
    /// Public for testing; normally called internally by startWaveForRound().
    std::vector<int> generateWaveComposition(int round);

    // ---- wave system ----

    /**
     * @brief Generate and start a wave for the given round number.
     *
     * Computes the HP budget, determines available bloon ranks,
     * fills the wave composition, and begins timed spawning.
     */
    void startWaveForRound(int round);

    /// Call every frame from the logic thread.
    void update(float dt);

    /// Draw all living bloons (call from render thread).
    void draw(sf::RenderWindow& window);

    /// Kill all bloons and join their threads.
    void clear();

    /// How many bloons are currently alive on the field?
    int activeCount() const;

    /// How many bloons leaked (reached the exit)?
    int leakedCount() const { return _leakedCount; }

    /// Collect accumulated gold from popped bloons (resets counter).
    int popReward();

    /**
     * @brief Find the first alive bloon within `range` pixels of `pos`.
     *
     * "First" means furthest along the path (highest waypoint index).
     * Returns nullptr if no bloon is in range.  Thread-safe.
     */
    std::shared_ptr<Bloon> getFirstBloonInRange(sf::Vector2f pos, float range) const;

    /// Last = bloon least far along the path (lowest waypoint index) within range.
    std::shared_ptr<Bloon> getLastBloonInRange(sf::Vector2f pos, float range) const;

    /// Strong = bloon with the highest current HP within range.
    std::shared_ptr<Bloon> getStrongestBloonInRange(sf::Vector2f pos, float range) const;

    /// Weak = bloon with the lowest current HP within range.
    std::shared_ptr<Bloon> getWeakestBloonInRange(sf::Vector2f pos, float range) const;

    /// Return all alive bloons within range of pos (used by pierce projectiles).
    std::vector<std::shared_ptr<Bloon>> getBloonsInRange(sf::Vector2f pos, float range) const;

    /**
     * @brief Damage all alive bloons within `radius` pixels of `pos`.
     *
     * Used for AoE projectiles like bombs. Thread-safe.
     */
    void damageAllInRadius(sf::Vector2f pos, float radius, int damage, int layerPenetration = 0) const;

    /**
     * @brief Freeze all alive bloons within `radius` pixels of `pos` for `duration` seconds.
     *
     * Used by the Ice Tower. Thread-safe.
     */
    void freezeAllInRadius(sf::Vector2f pos, float radius, float duration) const;

    /**
     * @brief Slow all alive bloons within `radius` pixels of `pos`.
     * @param forceSlowable  If true, ignores the isSlowable() check (for corrosive glue).
     */
    void slowAllInRadius(sf::Vector2f pos, float radius, float factor, float duration,
                         bool forceSlowable = false) const;

private:
    void reapFinished();

    mutable std::mutex _bloonsMutex;
    std::vector<std::shared_ptr<Bloon>> _bloons;

    // Path data
    std::vector<sf::Vector2f> _waypoints;
    float _scaleFactor = 1.0f;

    // Wave spawning state
    std::vector<int> _waveQueue;  // ranks still to spawn this wave
    float _waveInterval = 0.5f;
    float _waveTimer = 0.0f;

    int _leakedCount = 0;
    int _pendingReward = 0;  // gold accumulated from popped bloons
};
