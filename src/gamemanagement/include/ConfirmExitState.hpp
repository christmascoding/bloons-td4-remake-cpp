#pragma once

#include "State.hpp"
#include "Button.hpp"
#include <functional>
#include <memory>

enum class ExitAction { ReturnToMap, CloseWindow };

class ConfirmExitState : public State {
public:
    ConfirmExitState(GameDataRef data, ExitAction action);

    void init() override;
    void handleInput() override;
    void update(float) override {}
    void draw(float dt) override;
    void pause() override {}
    void resume() override {}

private:
    void setupUI();

    GameDataRef _data;
    ExitAction _action;

    sf::FloatRect _dialogRect;
    std::unique_ptr<Button> _yesButton;
    std::unique_ptr<Button> _noButton;
    sf::Vector2f _mousePos;
};
