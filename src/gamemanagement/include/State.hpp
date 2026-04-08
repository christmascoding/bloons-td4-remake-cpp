#pragma once

#include <memory>
#include <SFML/Graphics.hpp>

// Forward declaration
struct GameData;
using GameDataRef = std::shared_ptr<GameData>;

/**
 * @class State
 * @brief Abstract base class for all game states
 *
 * Defines the interface that all game states must implement.
 * States handle their own logic, rendering, input, and lifecycle.
 */
class State {
public:
    virtual ~State() = default;

    /**
     * @brief Initialize the state
     * Called when the state becomes active
     */
    virtual void init() = 0;

    /**
     * @brief Handle input events
     * Process keyboard, mouse, etc. events
     */
    virtual void handleInput() = 0;

    /**
     * @brief Update game logic
     * @param dt Delta time in seconds
     */
    virtual void update(float dt) = 0;

    /**
     * @brief Render the state
     * @param dt Delta time in seconds
     */
    virtual void draw(float dt) = 0;

    /**
     * @brief Called when state is paused (another state pushed on top)
     */
    virtual void pause() {}

    /**
     * @brief Called when state is resumed (state on top was removed)
     */
    virtual void resume() {}
};

using StateRef = std::unique_ptr<State>;
