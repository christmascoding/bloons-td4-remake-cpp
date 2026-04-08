#include "ConfirmExitState.hpp"
#include "AssetManager.hpp"
#include "Game.hpp"
#include <iostream>

ConfirmExitState::ConfirmExitState(GameDataRef data, ExitAction action) : _data(data), _action(action) {}

void ConfirmExitState::init() {
    _data->window.setView(_data->getScaledView());

    sf::FloatRect vis = _data->getVisibleRect();
    float cx = vis.position.x + vis.size.x / 2.0f;
    float cy = vis.position.y + vis.size.y / 2.0f;
    _dialogRect = {{cx - 200.0f, cy - 100.0f}, {400.0f, 200.0f}};

    setupUI();
}

void ConfirmExitState::setupUI() {
    try {
        const sf::Font& font = AssetManager::getFont("default");

        // Two 140×50 buttons, side by side, centred in the dialog
        float btnW = 140.0f;
        float btnH = 50.0f;
        float gap = 20.0f;
        float totalW = btnW * 2.0f + gap;
        float btnY = _dialogRect.position.y + _dialogRect.size.y - btnH - 20.0f;
        float leftX = _dialogRect.position.x + (_dialogRect.size.x - totalW) / 2.0f;
        float rightX = leftX + btnW + gap;

        _yesButton = std::make_unique<Button>(sf::Vector2f(leftX, btnY), sf::Vector2f(btnW, btnH), "Yes", font);
        _yesButton->setIdleColor(sf::Color(150, 0, 0));
        _yesButton->setHoverColor(sf::Color(200, 0, 0));
        _yesButton->setPressColor(sf::Color(100, 0, 0));

        _noButton = std::make_unique<Button>(sf::Vector2f(rightX, btnY), sf::Vector2f(btnW, btnH), "No", font);
        _noButton->setIdleColor(sf::Color(100, 100, 100));
        _noButton->setHoverColor(sf::Color(150, 150, 150));
        _noButton->setPressColor(sf::Color(70, 70, 70));

    } catch (const std::exception& e) {
        std::cerr << "ConfirmExitState::setupUI – " << e.what() << std::endl;
    }
}

void ConfirmExitState::handleInput() {
    while (const std::optional<sf::Event> event = _data->window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            if (_action == ExitAction::ReturnToMap) {
                _data->machine.removeState();  // Remove ConfirmExitState
                _data->machine.removeState();  // Remove GameState
            } else {
                _data->window.close();
            }
            return;
        }
        if (event->getIf<sf::Event::Resized>()) {
            _data->window.setView(_data->getScaledView());
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::Escape) {
                _data->machine.removeState();
                return;
            }
        }
        if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>();
            mousePressed && mousePressed->button == sf::Mouse::Button::Left) {
            sf::Vector2f click = _data->window.mapPixelToCoords({mousePressed->position.x, mousePressed->position.y});

            if (_yesButton && _yesButton->getGlobalBounds().contains(click)) {
                if (_action == ExitAction::ReturnToMap) {
                    // Remove both ConfirmExitState and GameState so we go back to MapSelector
                    // The cleanup was already done in GameState::pause()
                    _data->machine.removeState();  // First removal queued
                    _data->machine.removeState();  // Second removal queued (will process next frame)
                } else {                           // CloseWindow
                    _data->window.close();
                }
                return;
            }
            if (_noButton && _noButton->getGlobalBounds().contains(click)) {
                _data->machine.removeState();
                return;
            }
        }
    }

    _mousePos = _data->window.mapPixelToCoords(sf::Mouse::getPosition(_data->window));
    if (_yesButton) {
        _yesButton->update(_mousePos);
        _yesButton->resetClicked();
    }
    if (_noButton) {
        _noButton->update(_mousePos);
        _noButton->resetClicked();
    }
}

void ConfirmExitState::draw(float /*dt*/) {
    _data->window.clear(sf::Color(30, 10, 10));

    // Dialog card
    sf::RectangleShape card(_dialogRect.size);
    card.setPosition(_dialogRect.position);
    card.setFillColor(sf::Color(40, 60, 95));
    card.setOutlineColor(sf::Color(80, 120, 180));
    card.setOutlineThickness(2.0f);
    _data->window.draw(card);

    // Question text
    try {
        const sf::Font& font = AssetManager::getFont("default");
        sf::Text question(font, "Are you sure you want to quit?", 22);
        question.setFillColor(sf::Color::White);
        sf::FloatRect tb = question.getLocalBounds();
        question.setOrigin({tb.position.x + tb.size.x / 2.0f, tb.position.y + tb.size.y / 2.0f});
        question.setPosition(
            {_dialogRect.position.x + _dialogRect.size.x / 2.0f, _dialogRect.position.y + _dialogRect.size.y * 0.30f});
        _data->window.draw(question);
    } catch (const std::out_of_range&) {
    }

    if (_yesButton)
        _yesButton->draw(_data->window);
    if (_noButton)
        _noButton->draw(_data->window);
}
