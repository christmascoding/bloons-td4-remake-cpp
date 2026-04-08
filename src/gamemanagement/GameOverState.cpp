#include "GameOverState.hpp"
#include "MenuState.hpp"
#include "AssetManager.hpp"
#include "Game.hpp"
#include "UIConstants.hpp"
#include <iostream>

GameOverState::GameOverState(GameDataRef data, int round) : _data(data), _round(round) {}

void GameOverState::init() {
    // Set initial view with proper scaling
    _data->window.setView(_data->getScaledView());
    setupUI();
}

void GameOverState::handleInput() {
    while (const std::optional<sf::Event> event = _data->window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _data->window.close();
            return;
        }
        if (event->getIf<sf::Event::Resized>()) {
            _data->window.setView(_data->getScaledView());
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::Escape || keyPressed->code == sf::Keyboard::Key::Enter) {
                // Return to main menu
                _data->machine.addState(std::make_unique<MenuState>(_data), true);
                return;
            }
        }
        if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>();
            mousePressed && mousePressed->button == sf::Mouse::Button::Left) {
            sf::Vector2f click = _data->window.mapPixelToCoords({mousePressed->position.x, mousePressed->position.y});

            // "Main Menu" button
            if (_buttons.size() >= 1 && _buttons[0]->getGlobalBounds().contains(click)) {
                _data->machine.addState(std::make_unique<MenuState>(_data), true);
                return;
            }

            // "Quit" button
            if (_buttons.size() >= 2 && _buttons[1]->getGlobalBounds().contains(click)) {
                _data->window.close();
                return;
            }
        }
    }

    _lastMousePos = _data->window.mapPixelToCoords(sf::Mouse::getPosition(_data->window));

    for (auto& button : _buttons) {
        button->update(_lastMousePos);
        button->resetClicked();
    }
}

void GameOverState::update(float /*dt*/) {
    // Intentionally empty – all SFML input calls MUST live in handleInput()
}

void GameOverState::draw(float dt) {
    _data->window.clear(sf::Color(30, 10, 10));

    // Position text relative to visible area
    sf::FloatRect vis = _data->getVisibleRect();
    float centerX = vis.position.x + vis.size.x / 2.0f;

    try {
        const sf::Font& font = AssetManager::getFont("default");

        // --- "GAME OVER" title ---
        sf::Text title(font, "GAME OVER", 90);
        title.setFillColor(sf::Color(220, 30, 30));
        title.setStyle(sf::Text::Bold);
        sf::FloatRect titleBounds = title.getLocalBounds();
        title.setOrigin(
            {titleBounds.position.x + titleBounds.size.x / 2.0f, titleBounds.position.y + titleBounds.size.y / 2.0f});
        title.setPosition({centerX, vis.position.y + vis.size.y * 0.20f});
        _data->window.draw(title);

        // --- Round reached ---
        sf::Text roundText(font, "You survived until round " + std::to_string(_round), 36);
        roundText.setFillColor(sf::Color(200, 200, 200));
        sf::FloatRect roundBounds = roundText.getLocalBounds();
        roundText.setOrigin(
            {roundBounds.position.x + roundBounds.size.x / 2.0f, roundBounds.position.y + roundBounds.size.y / 2.0f});
        roundText.setPosition({centerX, vis.position.y + vis.size.y * 0.38f});
        _data->window.draw(roundText);

        // --- Subtitle ---
        sf::Text sub(font, "All bloons have escaped!", 24);
        sub.setFillColor(sf::Color(160, 160, 160));
        sf::FloatRect subBounds = sub.getLocalBounds();
        sub.setOrigin({subBounds.position.x + subBounds.size.x / 2.0f, subBounds.position.y + subBounds.size.y / 2.0f});
        sub.setPosition({centerX, vis.position.y + vis.size.y * 0.46f});
        _data->window.draw(sub);

    } catch (const std::out_of_range&) {
        // Font not loaded — skip text rendering
    }

    // Draw buttons
    for (auto& button : _buttons) {
        button->draw(_data->window);
    }
}

void GameOverState::setupUI() {
    _buttons.clear();

    // Layout relative to visible area
    sf::FloatRect vis = _data->getVisibleRect();
    float centerX = vis.position.x + vis.size.x / 2.0f;
    float buttonX = centerX - UI::STD_BTN_WIDTH / 2.0f;
    float startY = vis.position.y + vis.size.y * 0.58f;

    try {
        const sf::Font& font = AssetManager::getFont("default");

        // "Main Menu" button
        _buttons.push_back(std::make_unique<Button>(
            sf::Vector2f(buttonX, startY), sf::Vector2f(UI::STD_BTN_WIDTH, UI::STD_BTN_HEIGHT), "Main Menu", font));
        _buttons.back()->setIdleColor(sf::Color(0, 100, 200));
        _buttons.back()->setHoverColor(sf::Color(0, 150, 255));
        _buttons.back()->setPressColor(sf::Color(0, 50, 150));

        // "Quit" button
        _buttons.push_back(std::make_unique<Button>(sf::Vector2f(buttonX, startY + UI::STD_BTN_SPACING),
                                                    sf::Vector2f(UI::STD_BTN_WIDTH, UI::STD_BTN_HEIGHT), "Quit", font));
        _buttons.back()->setIdleColor(sf::Color(150, 0, 0));
        _buttons.back()->setHoverColor(sf::Color(200, 0, 0));
        _buttons.back()->setPressColor(sf::Color(100, 0, 0));

    } catch (const std::exception& e) {
        std::cerr << "GameOverState::setupUI – could not create buttons: " << e.what() << std::endl;
    }
}

void GameOverState::resume() {
    _data->window.setView(_data->getScaledView());
    setupUI();
}
