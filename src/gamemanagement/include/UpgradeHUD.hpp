#pragma once

#include <SFML/Graphics.hpp>
#include "Tower.hpp"
#include <string>
#include <array>

/**
 * @class UpgradeHUD
 * @brief Bottom-screen panel that shows upgrade options for a selected tower.
 *
 * ### Layout (three panels, left → right)
 *
 *   ┌─────────────────────┐  ►  ┌──────────────────────┐  ►  ┌──────────────────────┐
 *   │  Tower name + Level │     │  Last bought upgrade  │     │  Next upgrade (green)│
 *   │  [First][Last]      │     │  (or "Not upgraded")  │     │  Description         │
 *   │  [Strong][Weak]     │     │  "Already Bought"     │     │  Buy for: $XXX       │
 *   │  Pops: XX           │     │                       │     │                      │
 *   │          [Sell $XX] │     │                       │     │                      │
 *   └─────────────────────┘     └──────────────────────┘     └──────────────────────┘
 *
 * ### Threading
 * UpgradeHUD is accessed exclusively under Game's `gameMutex` (all of
 * handleInput / update / draw run under that lock).  No additional mutex needed.
 */
class UpgradeHUD {
public:
    UpgradeHUD() = default;

    /**
     * @brief One-time setup.
     * @param x       Left edge in virtual coords
     * @param y       Top edge in virtual coords
     * @param w       Total width (map area width, no sidebar)
     * @param h       Total height (≈ 150 px)
     * @param font    Shared font reference (must outlive this object)
     */
    void init(float x, float y, float w, float h, const sf::Font& font);

    // ---- visibility ----

    /// Show the HUD for `tower`.  `currentMoney` is the player's current cash.
    void show(Tower* tower, int currentMoney);
    void hide();
    bool isVisible() const { return _visible; }

    /// Bounds of the HUD panel (used for click routing in GameState).
    sf::FloatRect getRect() const { return {sf::Vector2f{_x, _y}, sf::Vector2f{_w, _h}}; }

    // ---- input feed (render thread, under gameMutex) ----

    void feedMousePosition(sf::Vector2f pos);
    void feedClick(sf::Vector2f pos);

    // ---- game-state updates (logic thread, under gameMutex) ----

    /// Keep the displayed money in sync so affordability tints are correct.
    void setMoney(int money) { _money = money; }

    // ---- event polling (logic thread, under gameMutex) ----

    /// Returns true once if the player clicked the Buy button.
    bool pollUpgradePurchased();

    /// Returns true once if the player clicked Sell.
    bool pollSell();

    /**
     * @brief Returns true once if the targeting mode changed.
     * @param[out] newMode  The newly selected mode.
     */
    bool pollTargetModeChanged(TargetMode& newMode);

    /// Returns true once if the player clicked "Set Target" on a manual-aim tower.
    bool pollSetManualAim();

    // ---- rendering (render thread, under gameMutex) ----

    void draw(sf::RenderWindow& window);

    /// Word-wrap `text` to at most `maxCharsPerLine` characters per line.
    /// Public for testing.
    static std::string wordWrap(const std::string& text, size_t maxCharsPerLine);

private:
    // ---- helpers ----
    void drawGradientRect(sf::RenderWindow& window, sf::FloatRect rect, sf::Color topColor, sf::Color bottomColor);
    void drawPanel(sf::RenderWindow& window, sf::FloatRect rect, sf::Color bgTop, sf::Color bgBottom,
                   const std::string& title, const std::string& body, const std::string& footer, sf::Color footerColor,
                   bool dimmed = false);
    void drawArrow(sf::RenderWindow& window, float cx, float cy);
    // ---- layout ----
    float _x = 0, _y = 0, _w = 1080, _h = 150;

    // Computed rects (built in init / show)
    sf::FloatRect _leftRect;
    sf::FloatRect _midRect;
    sf::FloatRect _rightRect;
    sf::FloatRect _sellRect;
    std::array<sf::FloatRect, 4> _targetRects{};

    // ---- state ----
    bool _visible = false;
    Tower* _tower = nullptr;
    int _money = 0;

    sf::Font _font;
    bool _fontLoaded = false;

    sf::Vector2f _mousePos{0, 0};

    // Hover states (for visual feedback, written & read by render thread)
    bool _rightHovered = false;
    bool _sellHovered = false;
    int _hoveredTarget = -1;  ///< index into _targetRects, or -1

    // Pending events (set by render thread feedClick, consumed by logic thread poll*)
    bool _pendingUpgrade = false;
    bool _pendingSell = false;
    bool _pendingTargetModeChanged = false;
    TargetMode _pendingTargetMode = TargetMode::First;
    bool _pendingSetManualAim = false;

    // Manual aim button rect (for MortarTower)
    sf::FloatRect _manualAimRect{};
    bool _manualAimHovered = false;
};
