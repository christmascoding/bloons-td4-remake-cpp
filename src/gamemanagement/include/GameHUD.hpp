#pragma once

#include <SFML/Graphics.hpp>
#include "TowerButton.hpp"
#include <vector>
#include <string>
#include <mutex>
#include <thread>
#include <atomic>
#include <queue>
#include <optional>

/**
 * @class GameHUD
 * @brief In-game sidebar UI drawn over the play area
 *
 * Replicates the BTD4 right-hand sidebar:
 *   - Money & lives display
 *   - Tower selection grid (2 columns, sprite buttons)
 *   - Start Round / End Game / Save Game buttons
 *   - Round progress & status message bar
 *
 * ### Threading
 * GameHUD owns a dedicated **UI thread** that:
 *   - Processes the input event queue (mouse moves, clicks)
 *   - Updates button hover/press states
 *   - Manages UI animation timers
 *
 * The **render thread** calls draw() which reads current state under a lock.
 * The **logic thread** pushes game-state updates (money, lives, round) and
 * polls for UI-originated events (tower selected, start round clicked, …).
 *
 * All shared data is protected by `_mutex`.
 */
class GameHUD {
public:
    GameHUD();
    ~GameHUD();

    // ---- lifecycle (call from main/logic thread) ----

    /**
     * @brief One-time setup.  Loads assets and builds layout.
     * @param sidebarX      Left edge of the sidebar in virtual coords
     * @param sidebarWidth  Width of the sidebar
     * @param viewHeight    Height of the visible area
     * @param viewTop       Top Y coordinate of the visible area (default 0)
     */
    void init(float sidebarX, float sidebarWidth, float viewHeight, float viewTop = 0.0f);

    /// Start the background UI thread
    void startUIThread();

    /// Signal the UI thread to stop and join it
    void stopUIThread();

    // ---- input feed (call from render / input thread) ----

    /// Feed the current mouse position each frame
    void feedMousePosition(const sf::Vector2f& pos);

    /// Feed a mouse-button-down event
    void feedClick(const sf::Vector2f& pos);

    /// Feed a mouse-button-up event
    void feedRelease();

    // ---- game-state updates (call from logic thread) ----

    void setMoney(int money);
    void setLives(int lives);
    void setRound(int current, int total);
    void setDifficulty(const std::string& diff);
    void setMessage(const std::string& msg);
    void setRoundActive(bool active);
    void setSandboxMode(bool sandbox);

    // ---- event polling (call from logic thread) ----

    /// Returns the index of the newly-selected tower, or -1
    int pollSelectedTower();

    bool pollStartRound();
    bool pollEndGame();
    bool pollFastForward();
    bool pollSaveGame();

    /// Query whether fast-forward is currently active (for display).
    bool isFastForward() const;

    // ---- rendering (call from render thread) ----

    void draw(sf::RenderWindow& window);

private:
    // ---- internal helpers ----
    void buildLayout();
    void loadTowerButtons();
    void uiThreadLoop();
    void processInput();  // runs inside UI thread

    // ---- layout constants ----
    float _sidebarX = 0;
    float _sidebarW = 200;
    float _windowH = 720;
    float _viewTop = 0;

    static constexpr int COLS = 2;
    static constexpr int MAX_TOWERS = 16;
    static constexpr float BTN_W = 85.0f;
    static constexpr float BTN_H = 50.0f;
    static constexpr float BTN_GAP_X = 10.0f;
    static constexpr float BTN_GAP_Y = 4.0f;
    static constexpr float GRID_TOP = 75.0f;  // relative to sidebar top (0)

    // ---- tower buttons ----
    std::vector<TowerButton> _towerBtns;

    // ---- UI shapes & texts ----
    sf::RectangleShape _sidebarBg;
    sf::RectangleShape _moneyBg;
    sf::RectangleShape _livesBg;
    sf::RectangleShape _startRoundBg;
    sf::RectangleShape _endGameBg;
    sf::RectangleShape _saveGameBg;
    sf::RectangleShape _bottomBar;

    sf::Font _font;
    bool _fontLoaded = false;

    std::optional<sf::Text> _moneyText;
    std::optional<sf::Text> _livesText;
    std::optional<sf::Text> _messageText;

    // Icon sprites for money and lives displays
    sf::Texture _moneyIconTex;
    sf::Texture _livesIconTex;
    std::optional<sf::Sprite> _moneyIcon;
    std::optional<sf::Sprite> _livesIcon;
    std::optional<sf::Text> _startRoundLabel;
    std::optional<sf::Text> _endGameLabel;
    std::optional<sf::Text> _saveGameLabel;
    std::optional<sf::Text> _bottomBarText;

    // Fast-forward button sprites (1=idle, 2=hover, 3=active)
    sf::Texture _ffTexIdle;
    sf::Texture _ffTexHover;
    sf::Texture _ffTexActive;
    std::optional<sf::Sprite> _ffSprite;

    // ---- shared mutable state (guarded by _mutex) ----
    mutable std::mutex _mutex;

    // Game data
    int _money = 650;
    int _lives = 200;
    int _curRound = 0;
    int _totalRounds = 50;
    std::string _difficulty = "EASY";
    std::string _message;
    bool _roundActive = false;
    bool _sandboxMode = false;

    // Input state (written by main thread, read by UI thread)
    sf::Vector2f _mousePos{0, 0};
    bool _mouseDown = false;
    bool _clickPending = false;
    sf::Vector2f _clickPos{0, 0};

    // Selected tower (-1 = none)
    int _selectedTower = -1;
    bool _towerSelectionPending = false;

    // Action button events
    bool _startRoundPending = false;
    bool _endGamePending = false;
    bool _fastForwardPending = false;
    bool _fastForwardActive = false;
    bool _saveGamePending = false;

    // Button hover / press bookkeeping
    int _hoveredTower = -1;

    // Action button bounds (in window coords)
    sf::FloatRect _startRoundRect;
    sf::FloatRect _endGameRect;
    sf::FloatRect _fastForwardRect;
    sf::FloatRect _saveGameRect;
    bool _startRoundHovered = false;
    bool _endGameHovered = false;
    bool _fastForwardHovered = false;
    bool _saveGameHovered = false;

    // ---- UI thread ----
    std::thread _uiThread;
    std::atomic<bool> _running{false};
};
