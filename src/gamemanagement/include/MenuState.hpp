#pragma once

#include "State.hpp"
#include "Button.hpp"
#include "SaveManager.hpp"
#include <memory>
#include <vector>

/**
 * @class MenuState
 * @brief Main menu state with navigation
 *
 * Displays the main menu with buttons for:
 * - Play Game
 * - Settings
 * - Exit
 */
class MenuState : public State {
public:
    MenuState(GameDataRef data);
    ~MenuState() override = default;

    void init() override;
    void handleInput() override;
    void update(float dt) override;
    void draw(float dt) override;
    void pause() override;
    void resume() override;

private:
    GameDataRef _data;
    std::vector<std::unique_ptr<Button>> _buttons;
    sf::Vector2f _lastMousePos;
    bool _skipNextClick = false;  // Prevents accidental clicks after resume
    bool _hasSave = false;

    void setupUI();
};
