#include "MenuState.hpp"
#include "DifficultySelectorState.hpp"
#include "GameState.hpp"
#include "SettingsState.hpp"
#include "AssetManager.hpp"
#include "Game.hpp"
#include "UIConstants.hpp"
#include <iostream>

MenuState::MenuState(GameDataRef data) : _data(data), _lastMousePos(0.0f, 0.0f) {}

void MenuState::init() {
    // Set initial view with proper scaling
    _data->window.setView(_data->getScaledView());
    setupUI();
}

void MenuState::handleInput() {
    while (const std::optional<sf::Event> event = _data->window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _data->window.close();
            return;
        }

        if (event->getIf<sf::Event::Resized>()) {
            _data->window.setView(_data->getScaledView());
        }

        // Skip click processing until the mouse is released after resuming.
        // This prevents accidental double-clicks when buttons overlap between states.
        if (_skipNextClick) {
            if (const auto* released = event->getIf<sf::Event::MouseButtonReleased>();
                released && released->button == sf::Mouse::Button::Left) {
                _skipNextClick = false;
            }
            continue;
        }

        // Use event-based click detection (edge-triggered) to avoid stale
        // click state when resuming from another state.
        if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>();
            mousePressed && mousePressed->button == sf::Mouse::Button::Left) {
            sf::Vector2f click = _data->window.mapPixelToCoords({mousePressed->position.x, mousePressed->position.y});

            if (_buttons.size() >= 4) {
                // Play button → difficulty selection
                if (_buttons[0]->getGlobalBounds().contains(click)) {
                    std::cout << "Play button clicked" << std::endl;
                    _data->machine.addState(std::make_unique<DifficultySelectorState>(_data), false);
                    return;
                }

                // Load Game button (index 1) — opens OS file picker
                if (_buttons[1]->getGlobalBounds().contains(click)) {
                    std::string path = SaveManager::showOpenDialog();
                    if (!path.empty()) {
                        auto save = SaveManager::load(path);
                        if (save) {
                            float mult = save->difficultyMultiplier;
                            GameConfig::instance().setDifficultyMultiplier(mult);
                            auto gameState = std::make_unique<GameState>(_data, save->mapId, *save);
                            _data->machine.addState(std::move(gameState), false);
                            return;
                        }
                    }
                    return;
                }

                // Settings button
                if (_buttons[2]->getGlobalBounds().contains(click)) {
                    std::cout << "Settings button clicked" << std::endl;
                    _data->machine.addState(std::make_unique<SettingsState>(_data), false);
                    return;
                }

                // Exit button
                if (_buttons[3]->getGlobalBounds().contains(click)) {
                    std::cout << "Exit button clicked" << std::endl;
                    _data->window.close();
                    return;
                }
            }
        }
    }

    // SFML input functions must only be called from the thread that owns the
    // window (main thread), otherwise X11 state gets corrupted on Linux.
    _lastMousePos = _data->window.mapPixelToCoords(sf::Mouse::getPosition(_data->window));

    // Update hover visuals only
    for (auto& button : _buttons) {
        button->update(_lastMousePos);
        button->resetClicked();  // discard stale polling-based clicks
    }
}

void MenuState::update(float /*dt*/) {
    // Intentionally empty – all SFML input calls MUST live in handleInput()
    // (main thread) to avoid corrupting the X11 event queue on Linux.
}

void MenuState::draw(float dt) {
    _data->window.clear(sf::Color(20, 20, 30));

    // Draw title relative to visible area
    try {
        sf::FloatRect vis = _data->getVisibleRect();
        const sf::Font& font = AssetManager::getFont("default");
        sf::Text title(font, "Bloons TD 4", 80);
        title.setFillColor(sf::Color(100, 200, 255));
        sf::FloatRect titleBounds = title.getLocalBounds();
        title.setPosition(
            {vis.position.x + (vis.size.x - titleBounds.size.x) / 2.0f, vis.position.y + vis.size.y * 0.06f});
        _data->window.draw(title);
    } catch (const std::out_of_range&) {
        // Font not loaded, skip drawing title
    }

    // Draw buttons
    for (auto& button : _buttons) {
        button->draw(_data->window);
    }
}

void MenuState::pause() {
    std::cout << "Menu paused" << std::endl;
}

void MenuState::resume() {
    std::cout << "Menu resumed" << std::endl;

    // Skip the next click to prevent accidental double-clicks when buttons
    // overlap between states (e.g., Settings Back button overlaps Exit button)
    _skipNextClick = true;

    // Rebuild layout for potentially changed scale factor
    _buttons.clear();
    setupUI();

    // Ensure view is up to date
    _data->window.setView(_data->getScaledView());
}

void MenuState::setupUI() {
    // Load font from assets directory
    std::vector<std::string> fontPaths = {"assets/Open_Sans/static/OpenSans-Regular.ttf", "assets/arial.ttf"};

    bool fontLoaded = false;
    for (const auto& path : fontPaths) {
        try {
            AssetManager::loadFont("default", path);
            fontLoaded = true;
            break;
        } catch (const std::exception&) {
            continue;
        }
    }

    if (!fontLoaded) {
        std::cerr << "Warning: Could not load any font. UI text will be missing." << std::endl;
        std::cerr << "Please download a .ttf font (e.g. OpenSans) to the assets/ folder." << std::endl;
    }

    _hasSave = SaveManager::hasSave();

    // Layout relative to visible area for proper HiDPI scaling
    sf::FloatRect vis = _data->getVisibleRect();
    float centerX = vis.position.x + vis.size.x / 2.0f;
    float buttonX = centerX - UI::STD_BTN_WIDTH / 2.0f;
    float startY = vis.position.y + vis.size.y * 0.30f;

    try {
        // Play button (index 0)
        _buttons.push_back(std::make_unique<Button>(sf::Vector2f(buttonX, startY),
                                                    sf::Vector2f(UI::STD_BTN_WIDTH, UI::STD_BTN_HEIGHT), "Play Game",
                                                    AssetManager::getFont("default")));
        _buttons.back()->setIdleColor(sf::Color(0, 100, 200));
        _buttons.back()->setHoverColor(sf::Color(0, 150, 255));
        _buttons.back()->setPressColor(sf::Color(0, 50, 150));

        // Load Game button (index 1) — always enabled; dialog handles the "no saves" case
        _buttons.push_back(std::make_unique<Button>(sf::Vector2f(buttonX, startY + UI::STD_BTN_SPACING),
                                                    sf::Vector2f(UI::STD_BTN_WIDTH, UI::STD_BTN_HEIGHT), "Load Game",
                                                    AssetManager::getFont("default")));
        _buttons.back()->setIdleColor(sf::Color(0, 120, 80));
        _buttons.back()->setHoverColor(sf::Color(0, 170, 110));
        _buttons.back()->setPressColor(sf::Color(0, 70, 50));

        // Settings button (index 2)
        _buttons.push_back(std::make_unique<Button>(sf::Vector2f(buttonX, startY + UI::STD_BTN_SPACING * 2),
                                                    sf::Vector2f(UI::STD_BTN_WIDTH, UI::STD_BTN_HEIGHT), "Settings",
                                                    AssetManager::getFont("default")));
        _buttons.back()->setIdleColor(sf::Color(100, 100, 100));
        _buttons.back()->setHoverColor(sf::Color(150, 150, 150));
        _buttons.back()->setPressColor(sf::Color(50, 50, 50));

        // Exit button (index 3)
        _buttons.push_back(std::make_unique<Button>(sf::Vector2f(buttonX, startY + UI::STD_BTN_SPACING * 3),
                                                    sf::Vector2f(UI::STD_BTN_WIDTH, UI::STD_BTN_HEIGHT), "Exit",
                                                    AssetManager::getFont("default")));
        _buttons.back()->setIdleColor(sf::Color(150, 0, 0));
        _buttons.back()->setHoverColor(sf::Color(200, 0, 0));
        _buttons.back()->setPressColor(sf::Color(100, 0, 0));
    } catch (const std::exception& e) {
        std::cerr << "Error setting up UI: " << e.what() << std::endl;
    }
}
