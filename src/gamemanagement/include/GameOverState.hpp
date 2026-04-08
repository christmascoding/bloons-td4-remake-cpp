#pragma once

#include "State.hpp"
#include "Button.hpp"
#include <memory>
#include <vector>

/**
 * @class GameOverState
 * @brief Displayed when the player loses all lives
 *
 * Shows a "Game Over" message with the round the player reached
 * and offers buttons to return to the main menu or quit.
 */
class GameOverState : public State {
public:
    /**
     * @param data      Shared game data (window, state machine, …)
     * @param round     The round the player reached before losing
     */
    GameOverState(GameDataRef data, int round);
    ~GameOverState() override = default;

    void init() override;
    void handleInput() override;
    void update(float dt) override;
    void draw(float dt) override;
    void pause() override {}
    void resume() override;

private:
    GameDataRef _data;
    int _round;

    // UI elements
    std::vector<std::unique_ptr<Button>> _buttons;
    sf::Vector2f _lastMousePos;

    void setupUI();
};
