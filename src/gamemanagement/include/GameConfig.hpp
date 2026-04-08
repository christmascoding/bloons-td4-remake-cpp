#pragma once

#include <string>
#include <unordered_map>
#include <atomic>

/**
 * @class GameConfig
 * @brief Unified configuration system for all game parameters
 *
 * Loads a simple INI-style config file and provides typed accessors.
 * Format example:
 *
 *     [game]
 *     starting_money = 650
 *     starting_lives = 200
 *
 *     [bloons.red]
 *     hp = 1
 *     speed = 100
 *     reward = 2
 *
 * Keys are stored as "section.key", e.g. "game.starting_money".
 * This is a singleton — call GameConfig::instance() to access.
 */
class GameConfig {
public:
    /// Get the singleton instance.
    static GameConfig& instance();

    /// Load (or reload) from a file.  Call once at startup.
    bool load(const std::string& path);

    /// String lookup.  Returns `defaultVal` if key not found.
    std::string getString(const std::string& key, const std::string& defaultVal = "") const;

    /// Integer lookup.
    int getInt(const std::string& key, int defaultVal = 0) const;

    /// Float lookup.
    float getFloat(const std::string& key, float defaultVal = 0.0f) const;

    /// Bool lookup (accepts "true"/"1"/"yes" as true).
    bool getBool(const std::string& key, bool defaultVal = false) const;

    /// Check whether a key exists.
    bool hasKey(const std::string& key) const;

    /// Set a string value (in-memory until save() is called).
    void setString(const std::string& key, const std::string& value);

    /// Set an int value.
    void setInt(const std::string& key, int value);

    /// Set a float value.
    void setFloat(const std::string& key, float value);

    /// Set a bool value.
    void setBool(const std::string& key, bool value);

    /// Save current configuration to file.
    bool save(const std::string& path);

    /// For debugging — dump all loaded key/value pairs.
    void dump() const;

    // ---- runtime speed multiplier (thread-safe) ----

    /// Get the current game-speed multiplier (1.0 = normal).
    float getSpeedMultiplier() const { return _speedMultiplier.load(std::memory_order_relaxed); }

    /// Set the game-speed multiplier (e.g. 3.0 for fast-forward).
    void setSpeedMultiplier(float m) { _speedMultiplier.store(m, std::memory_order_relaxed); }

    // ---- difficulty (thread-safe) ----

    /// Cost multiplier driven by selected difficulty (1.0 = Beginner).
    float getDifficultyMultiplier() const { return _difficultyMultiplier.load(std::memory_order_relaxed); }
    void setDifficultyMultiplier(float m) { _difficultyMultiplier.store(m, std::memory_order_relaxed); }

    /// Apply integer cost scaled by the current difficulty multiplier.
    int scaledCost(int baseEasyCost) const {
        return static_cast<int>(baseEasyCost * _difficultyMultiplier.load(std::memory_order_relaxed));
    }

private:
    GameConfig() = default;

    // "section.key" → "value"
    std::unordered_map<std::string, std::string> _data;
    bool _loaded = false;

    std::atomic<float> _speedMultiplier{1.0f};
    std::atomic<float> _difficultyMultiplier{1.0f};
};
