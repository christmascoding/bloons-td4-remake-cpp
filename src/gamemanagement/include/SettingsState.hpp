#pragma once

#include "State.hpp"
#include "Button.hpp"
#include "Slider.hpp"
#include "Game.hpp"
#include <vector>
#include <memory>

/**
 * @class SettingsState
 * @brief Settings screen with toggle options
 *
 * Accessible from the main menu.  Lets the player toggle
 * debug / convenience overlays that persist in GameData::settings.
 */
class SettingsState : public State {
public:
    explicit SettingsState(GameDataRef data);
    ~SettingsState() override = default;

    void init() override;
    void handleInput() override;
    void update(float dt) override;
    void draw(float dt) override;
    void pause() override {}
    void resume() override;

private:
    void rebuildToggleLabels();
    void buildLayout();

    GameDataRef _data;

    std::unique_ptr<sf::Text> _title;

    // Toggle buttons (label is updated to show current value)
    std::unique_ptr<Button> _pathToggle;
    std::unique_ptr<Button> _overlayToggle;
    std::unique_ptr<Button> _applyButton;
    std::unique_ptr<Button> _backButton;

    std::unique_ptr<sf::Text> _pathLabel;
    std::unique_ptr<sf::Text> _overlayLabel;

    // Scale factor slider
    std::unique_ptr<Slider> _scaleSlider;
    std::unique_ptr<sf::Text> _scaleLabel;

    // Scale overflow warning
    std::unique_ptr<sf::Text> _warningText;

    // Pending scale factor (staged until Apply is clicked)
    float _pendingScaleFactor = 1.0f;

    // Maximum safe scale for this layout
    float _maxSafeScale = 2.0f;
};
