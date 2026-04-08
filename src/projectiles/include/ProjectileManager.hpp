#pragma once

#include "Projectile.hpp"
#include <vector>
#include <memory>
#include <mutex>

/**
 * @class ProjectileManager
 * @brief Owns all active projectiles.  Handles spawning, drawing, and cleanup.
 *
 * Thread safety: projectiles are added from tower attack threads and drawn
 * from the render thread.  A mutex protects the projectile list.
 */
class ProjectileManager {
public:
    ProjectileManager() = default;
    ~ProjectileManager();

    /**
     * @brief Add a launched projectile (thread-safe).
     *
     * Call this from a tower's attack thread after creating and launching
     * the projectile.  Ownership is transferred here.
     */
    void addProjectile(std::unique_ptr<Projectile> proj);

    /// Clean up finished projectiles (call from logic thread).
    void update();

    /// Draw all active projectiles (call from render thread).
    void draw(sf::RenderWindow& window) const;

    /// Kill all projectile threads and clear the list.
    void clear();

    /// Remove only RoadSpike projectiles (called between rounds).
    void clearRoadSpikes();

    /// Number of active projectiles.
    int count() const;

private:
    mutable std::mutex _mutex;
    std::vector<std::unique_ptr<Projectile>> _projectiles;
};
