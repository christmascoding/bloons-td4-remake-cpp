#pragma once

#include <SFML/Graphics.hpp>
#include <thread>
#include <atomic>
#include <mutex>
#include <memory>
#include <string>

class Bloon;         // forward declaration
class BloonManager;  // forward declaration

/**
 * @class Projectile
 * @brief Abstract base class for all projectile types
 *
 * Each projectile runs its own **child thread** that advances it
 * toward its target position.  When it reaches the target (or a
 * bloon in its path), it applies damage and marks itself finished.
 *
 * Subclasses must implement:
 *   - getDamage()        how many HP to remove
 *   - getSpeed()         pixels per second
 *   - getAssetPath()     path to the sprite PNG
 *   - getTypeName()      e.g. "Dart"
 */
class Projectile {
public:
    Projectile();
    virtual ~Projectile();

    // --- identity (override in subclasses) ---
    virtual int getDamage() const = 0;             // HP removed on hit
    virtual float getSpeed() const = 0;            // px / second
    virtual std::string getAssetPath() const = 0;  // e.g. "../assets/Projectiles/Dart/1.png"
    virtual std::string getTypeName() const = 0;
    virtual float getMaxTravel() const { return 400.0f; }  // max flight distance (px)
    /// How many bloons this projectile can pierce before expiring (1 = no pierce).
    virtual int getPierceCount() const { return 1; }
    /// Render size in pixels (desired height of the sprite on-screen, before display scale).
    virtual float getDrawSize() const { return 35.0f; }
    /// If true the projectile re-reads the target bloon position every tick.
    virtual bool isHoming() const { return false; }
    /// Radius (px) around the projectile centre used for bloon collision detection.
    virtual float getHitRadius() const { return HIT_RADIUS; }
    /// Whether this projectile can pop frozen bloons.
    virtual bool canHitFrozen() const { return true; }
    /// How many bloon ranks to skip when the killing blow spawns children (0 = normal).
    virtual int getLayerPenetration() const { return 0; }
    /// Sprite angle offset to reconcile asset forward direction with flight direction.
    virtual float getSpriteAngleOffset() const { return 90.0f; }

    // --- lifecycle ---

    /// Load the projectile sprite from disk (virtual for custom loading in subclasses).
    virtual void loadAssets();

    /**
     * @brief Launch the projectile.
     * @param from     Starting position (tower location)
     * @param target   Target bloon (may move; we track it)
     * @param angle    Initial angle in degrees (0 = right, 90 = down)
     */
    void launch(sf::Vector2f from, std::shared_ptr<Bloon> target, float angleDeg);

    /// Ask the flight thread to stop.
    void kill();

    /// Block until the flight thread has exited.
    void join();

    /// Set the bloon manager for in-flight collision detection.
    void setBloonManager(BloonManager* bm) { _bloonManager = bm; }

    // --- queries (thread-safe) ---
    bool isFinished() const { return _finished.load(); }
    sf::Vector2f getPosition() const;
    float getAngle() const;

    // --- rendering (main / render thread) ---
    virtual void draw(sf::RenderWindow& window) const;  // can be overridden for custom animation

protected:
    /// Override to customise flight behaviour. Default: fly straight toward target.
    virtual void flightLoop();

    /// Called once when the projectile hits a bloon (after takeDamage).
    /// Override to add secondary effects (e.g. glue slow, freeze).
    virtual void onHit(std::shared_ptr<Bloon> /*target*/) {}

    // Shared state guarded by _mutex
    mutable std::mutex _mutex;
    sf::Vector2f _position{0, 0};
    float _angleDeg = 0.0f;        // rotation in degrees
    std::weak_ptr<Bloon> _target;  // bloon we're aimed at (safe ref)

    // Game system pointer for collision checks during flight
    BloonManager* _bloonManager = nullptr;

    // Thread control
    std::thread _thread;
    std::atomic<bool> _finished{false};
    std::atomic<bool> _stopRequested{false};

    // Sprite (loaded once, read-only after loadAssets)
    // _cachedTex points into AssetManager so all instances of the same projectile
    // type share one GPU texture object.  _texture is kept as a fallback for
    // subclasses (e.g. BoomerangProjectile) that manage their own textures.
    sf::Texture _texture;
    const sf::Texture* _cachedTex = nullptr;
    bool _assetsLoaded = false;

    static constexpr float HIT_RADIUS = 12.0f;  // distance to count as a hit

    // Global thread-count throttle — prevents OS thread exhaustion under heavy load.
    static std::atomic<int> s_liveProjectileThreads;
    static constexpr int MAX_PROJECTILE_THREADS = 180;
};
