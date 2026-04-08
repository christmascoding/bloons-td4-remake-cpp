#include "SettingsState.hpp"
#include "AssetManager.hpp"
#include "GameConfig.hpp"
#include "UIConstants.hpp"
#include <iostream>

SettingsState::SettingsState(GameDataRef data) : _data(data) {
    // Initialize pending scale factor with current value
    _pendingScaleFactor = _data->settings.scaleFactor;
}

void SettingsState::init() {
    // Set initial view
    _data->window.setView(_data->getScaledView());
    buildLayout();
}

void SettingsState::buildLayout() {
    // Reset all UI elements
    _pathToggle.reset();
    _overlayToggle.reset();
    _scaleSlider.reset();
    _applyButton.reset();
    _backButton.reset();

    // Layout relative to visible area
    sf::FloatRect vis = _data->getVisibleRect();
    float centerX = vis.position.x + vis.size.x / 2.0f;

    // ---- Title ----
    try {
        const sf::Font& font = AssetManager::getFont("default");
        _title = std::make_unique<sf::Text>(font, "Settings", 60);
        _title->setFillColor(sf::Color::White);
        sf::FloatRect b = _title->getLocalBounds();
        _title->setPosition({vis.position.x + (vis.size.x - b.size.x) / 2.0f, vis.position.y + UI::MARGIN});
    } catch (...) {
    }

    float btnW = UI::STD_BTN_WIDTH;
    float btnH = UI::STD_BTN_HEIGHT;
    float btnX = centerX - btnW / 2.0f;
    float startY = vis.position.y + UI::MARGIN + 80.0f + 20.0f;  // title height + gap
    float spacing = UI::STD_BTN_SPACING;

    // Compute max safe scale: layout needs title + 2 toggles + slider + apply + back
    // Total height from top of visible area to bottom of last button
    float layoutH = UI::MARGIN + 80.0f + 20.0f  // title + gap
                    + spacing * 4.25f + btnH    // buttons area
                    + UI::MARGIN;               // bottom margin
    _maxSafeScale = GameData::maxSafeScale(layoutH);

    try {
        const sf::Font& font = AssetManager::getFont("default");

        // Path debug toggle
        _pathToggle = std::make_unique<Button>(sf::Vector2f(btnX, startY), sf::Vector2f(btnW, btnH),
                                               "",  // set dynamically
                                               font);
        _pathToggle->setIdleColor(sf::Color(60, 60, 80));
        _pathToggle->setHoverColor(sf::Color(90, 90, 120));
        _pathToggle->setPressColor(sf::Color(40, 40, 60));

        _pathLabel = std::make_unique<sf::Text>(font, "", 18);
        _pathLabel->setFillColor(sf::Color(200, 200, 200));
        _pathLabel->setPosition({btnX + 12, startY - 26});

        // Placement overlay toggle
        _overlayToggle =
            std::make_unique<Button>(sf::Vector2f(btnX, startY + spacing), sf::Vector2f(btnW, btnH), "", font);
        _overlayToggle->setIdleColor(sf::Color(60, 60, 80));
        _overlayToggle->setHoverColor(sf::Color(90, 90, 120));
        _overlayToggle->setPressColor(sf::Color(40, 40, 60));

        _overlayLabel = std::make_unique<sf::Text>(font, "", 18);
        _overlayLabel->setFillColor(sf::Color(200, 200, 200));
        _overlayLabel->setPosition({btnX + 12, startY + spacing - 26});

        // UI element scale slider
        std::vector<float> scaleValues = {0.5f, 0.75f, 1.0f, 1.25f, 1.5f, 1.75f, 2.0f};
        _scaleSlider = std::make_unique<Slider>(sf::Vector2f(btnX, startY + spacing * 2 + 4),
                                                sf::Vector2f(btnW - 70, 24.0f), scaleValues, font);
        _scaleSlider->setValue(_pendingScaleFactor);

        _scaleLabel = std::make_unique<sf::Text>(font, "UI Element Scale:", 18);
        _scaleLabel->setFillColor(sf::Color(200, 200, 200));
        _scaleLabel->setPosition({btnX + 12, startY + spacing * 2 - 26});

        // Warning text (hidden by default)
        _warningText = std::make_unique<sf::Text>(font, "", 14);
        _warningText->setFillColor(sf::Color(255, 80, 80));
        _warningText->setPosition({btnX, startY + spacing * 2 + 34});

        // Apply button
        _applyButton = std::make_unique<Button>(sf::Vector2f(btnX, startY + spacing * 3.25f), sf::Vector2f(btnW, btnH),
                                                "Apply Changes", font);
        _applyButton->setIdleColor(sf::Color(0, 100, 0));
        _applyButton->setHoverColor(sf::Color(0, 150, 0));
        _applyButton->setPressColor(sf::Color(0, 70, 0));

        // Back button
        _backButton = std::make_unique<Button>(sf::Vector2f(btnX, startY + spacing * 4.25f), sf::Vector2f(btnW, btnH),
                                               "Back", font);
        _backButton->setIdleColor(sf::Color(150, 0, 0));
        _backButton->setHoverColor(sf::Color(200, 0, 0));
        _backButton->setPressColor(sf::Color(100, 0, 0));
    } catch (...) {
    }

    rebuildToggleLabels();

    // Flush stale events
    while (_data->window.pollEvent().has_value())
        ;
}

void SettingsState::handleInput() {
    while (const std::optional<sf::Event> event = _data->window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _data->window.close();
            return;
        }
        if (event->getIf<sf::Event::Resized>()) {
            _data->window.setView(_data->getScaledView());
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>();
            keyPressed && keyPressed->code == sf::Keyboard::Key::Escape) {
            _data->machine.removeState();
            return;
        }

        // Detect clicks via discrete SFML events (edge-triggered).
        if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>();
            mousePressed && mousePressed->button == sf::Mouse::Button::Left) {
            sf::Vector2f click = _data->window.mapPixelToCoords({mousePressed->position.x, mousePressed->position.y});

            if (_pathToggle && _pathToggle->getGlobalBounds().contains(click)) {
                _data->settings.showPathDebug = !_data->settings.showPathDebug;
                rebuildToggleLabels();
                std::cout << "Path debug: " << (_data->settings.showPathDebug ? "ON" : "OFF") << std::endl;
            } else if (_overlayToggle && _overlayToggle->getGlobalBounds().contains(click)) {
                _data->settings.showPlacementOverlay = !_data->settings.showPlacementOverlay;
                rebuildToggleLabels();
                std::cout << "Placement overlay: " << (_data->settings.showPlacementOverlay ? "ON" : "OFF")
                          << std::endl;
            } else if (_applyButton && _applyButton->getGlobalBounds().contains(click)) {
                // Safety clamp before applying
                if (_pendingScaleFactor > _maxSafeScale) {
                    _pendingScaleFactor = _maxSafeScale;
                    if (_scaleSlider)
                        _scaleSlider->setValue(_pendingScaleFactor);
                }

                _data->settings.scaleFactor = _pendingScaleFactor;
                _data->applyScaleFactor();

                // Save to config
                auto& cfg = GameConfig::instance();
                cfg.setFloat("display.scale_factor", _data->settings.scaleFactor);
                cfg.save("config.ini");

                // Rebuild layout for the new scale
                buildLayout();

                std::cout << "Applied scale factor: " << _data->settings.scaleFactor << std::endl;
            } else if (_backButton && _backButton->getGlobalBounds().contains(click)) {
                _data->machine.removeState();
                return;
            }
        }
    }
    // Update hover visuals (main thread only for X11 safety)
    sf::Vector2f mouse = _data->window.mapPixelToCoords(sf::Mouse::getPosition(_data->window));
    bool mouseDown = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);

    if (_pathToggle)
        _pathToggle->update(mouse);
    if (_overlayToggle)
        _overlayToggle->update(mouse);
    if (_applyButton)
        _applyButton->update(mouse);
    if (_backButton)
        _backButton->update(mouse);

    // Update scale slider - changes are staged until Apply is clicked
    if (_scaleSlider) {
        _scaleSlider->update(mouse, mouseDown);

        if (_scaleSlider->wasChanged()) {
            _pendingScaleFactor = _scaleSlider->getValue();
            _scaleSlider->resetChanged();

            // Validate against max safe scale
            if (_pendingScaleFactor > _maxSafeScale) {
                _pendingScaleFactor = _maxSafeScale;
                _scaleSlider->setValue(_pendingScaleFactor);
                if (_warningText)
                    _warningText->setString("Scale capped -- UI elements would not fit");
            } else {
                if (_warningText)
                    _warningText->setString("");
            }

            std::cout << "Pending scale factor: " << _pendingScaleFactor << std::endl;
        }
    }

    // Discard stale isClicked() from Button's internal polling
    if (_pathToggle)
        _pathToggle->resetClicked();
    if (_overlayToggle)
        _overlayToggle->resetClicked();
    if (_applyButton)
        _applyButton->resetClicked();
    if (_backButton)
        _backButton->resetClicked();
}

void SettingsState::update(float /*dt*/) {
    // Intentionally empty – all SFML input calls MUST live in handleInput()
}

void SettingsState::draw(float /*dt*/) {
    _data->window.clear(sf::Color(20, 20, 30));

    if (_title)
        _data->window.draw(*_title);
    if (_pathLabel)
        _data->window.draw(*_pathLabel);
    if (_overlayLabel)
        _data->window.draw(*_overlayLabel);
    if (_scaleLabel)
        _data->window.draw(*_scaleLabel);
    if (_warningText)
        _data->window.draw(*_warningText);

    if (_pathToggle)
        _pathToggle->draw(_data->window);
    if (_overlayToggle)
        _overlayToggle->draw(_data->window);
    if (_scaleSlider)
        _scaleSlider->draw(_data->window);
    if (_applyButton)
        _applyButton->draw(_data->window);
    if (_backButton)
        _backButton->draw(_data->window);
}

void SettingsState::resume() {
    // Sync pending scale factor with current setting when resuming
    _pendingScaleFactor = _data->settings.scaleFactor;

    // Rebuild layout for potentially changed scale
    buildLayout();

    // Ensure view is up to date
    _data->window.setView(_data->getScaledView());
}

void SettingsState::rebuildToggleLabels() {
    bool pathOn = _data->settings.showPathDebug;
    bool overlayOn = _data->settings.showPlacementOverlay;

    if (_pathLabel)
        _pathLabel->setString("Show bloon path waypoints:");
    if (_overlayLabel)
        _overlayLabel->setString("Show placement cursor overlay:");

    if (_pathToggle) {
        _pathToggle->setText(pathOn ? "Path Debug:  ON" : "Path Debug:  OFF");
        _pathToggle->setIdleColor(pathOn ? sf::Color(0, 100, 60) : sf::Color(60, 60, 80));
        _pathToggle->setHoverColor(pathOn ? sf::Color(0, 140, 80) : sf::Color(90, 90, 120));
        _pathToggle->setPressColor(pathOn ? sf::Color(0, 70, 40) : sf::Color(40, 40, 60));
    }
    if (_overlayToggle) {
        _overlayToggle->setText(overlayOn ? "Placement Cursor:  ON" : "Placement Cursor:  OFF");
        _overlayToggle->setIdleColor(overlayOn ? sf::Color(0, 100, 60) : sf::Color(60, 60, 80));
        _overlayToggle->setHoverColor(overlayOn ? sf::Color(0, 140, 80) : sf::Color(90, 90, 120));
        _overlayToggle->setPressColor(overlayOn ? sf::Color(0, 70, 40) : sf::Color(40, 40, 60));
    }
}
