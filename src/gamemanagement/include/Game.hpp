#pragma once

#include <memory>
#include <string>
#include <thread>
#include <mutex>
#include <SFML/Graphics.hpp>
#include "StateMachine.hpp"

/**
 * @struct GameSettings
 * @brief Global settings shared across all states
 */
enum class Difficulty { Beginner, Intermediate, Advanced };

struct GameSettings {
    bool showPathDebug = false;         // waypoint path overlay
    bool showPlacementOverlay = false;  // land/water cursor indicator
    float scaleFactor = 1.0f;           // UI scale multiplier (scales elements, not window)
                                        // Default auto-detected based on screen DPI
    Difficulty difficulty = Difficulty::Beginner;
};

struct GameData {
    StateMachine machine;
    sf::RenderWindow window;
    std::mutex gameMutex;
    GameSettings settings;

    // Virtual resolution constants (design resolution)
    static constexpr float VIRTUAL_WIDTH = 1280.0f;
    static constexpr float VIRTUAL_HEIGHT = 720.0f;

    /**
     * @brief Get a properly scaled view that maintains aspect ratio
     * @return sf::View with letterbox/pillarbox viewport
     */
    sf::View getScaledView() const;

    /**
     * @brief Get the visible rectangle in virtual coordinates for the current scale
     * @return FloatRect(left, top, width, height) of the visible area
     */
    sf::FloatRect getVisibleRect() const;

    /**
     * @brief Compute the maximum scale factor at which a layout fits vertically
     * @param requiredHeight Total height needed by the layout (in virtual coords)
     * @return Maximum safe scale factor
     */
    static float maxSafeScale(float requiredHeight);

    /**
     * @brief Apply the current scale factor by updating the view
     * Scales UI elements without resizing the window
     * Higher scale = larger UI elements (zoomed in)
     */
    void applyScaleFactor();
};

using GameDataRef = std::shared_ptr<GameData>;

class Game {
public:
    Game(int width, int height, std::string title);
    ~Game();

    void run();

private:
    void logicLoop();

    GameDataRef _data = std::make_shared<GameData>();
    bool _isRunning = false;
    std::thread _logicThread;
};