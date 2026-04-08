#include "MapSelectorState.hpp"
#include "GameState.hpp"
#include "AssetManager.hpp"
#include "UIConstants.hpp"
#include <iostream>

MapSelectorState::MapSelectorState(GameDataRef data) : _data(data) {}

void MapSelectorState::init() {
    // Set initial view with proper scaling
    _data->window.setView(_data->getScaledView());
    buildLayout();
}

void MapSelectorState::buildLayout() {
    _maps.clear();
    _backButton.reset();

    // Layout relative to visible area
    sf::FloatRect vis = _data->getVisibleRect();

    // ---- Title ----
    try {
        sf::Text title(AssetManager::getFont("default"), "Select a Map");
        title.setCharacterSize(60);
        title.setFillColor(sf::Color::White);
        sf::FloatRect bounds = title.getLocalBounds();
        title.setPosition({vis.position.x + (vis.size.x - bounds.size.x) / 2.0f, vis.position.y + UI::MARGIN});
        _title = title;
    } catch (...) {
    }

    // ---- Back button ----
    try {
        _backButton = std::make_unique<Button>(sf::Vector2f(vis.position.x + UI::MARGIN, vis.position.y + UI::MARGIN),
                                               sf::Vector2f(UI::COMPACT_BTN_W, UI::COMPACT_BTN_H), "Back",
                                               AssetManager::getFont("default"));
        _backButton->setIdleColor(sf::Color(100, 100, 100));
        _backButton->setHoverColor(sf::Color(150, 150, 150));
        _backButton->setPressColor(sf::Color(50, 50, 50));
    } catch (...) {
    }

    // ---- Map thumbnails (grid layout) ----
    struct MapDef {
        int id;
        std::string name;
    };
    std::vector<MapDef> available = {
        {1, "Twisted Savannah"},
        {2, "Grass Fields"},
    };

    const int cols = 2;
    const float labelH = 30.0f;
    const float hSpacing = 20.0f;
    const float vSpacing = 20.0f;
    const float startY = vis.position.y + 120.0f;
    const float totalW = vis.size.x - 2.0f * hSpacing;
    const float thumbW = (totalW - (cols - 1) * hSpacing) / cols;

    for (size_t i = 0; i < available.size(); ++i) {
        int mapId = available[i].id;
        std::string texName = "map_thumb_" + std::to_string(mapId);
        std::string path = "assets/Maps/maps_fullView/" + std::to_string(mapId) + ".png";

        try {
            sf::Texture& tex = AssetManager::loadTexture(texName, path);
            sf::Sprite sprite(tex);

            float scale = thumbW / tex.getSize().x;
            float thumbH = tex.getSize().y * scale;

            int col = static_cast<int>(i) % cols;
            int row = static_cast<int>(i) / cols;

            float x = vis.position.x + hSpacing + col * (thumbW + hSpacing);
            float y = startY + row * (thumbH + labelH + vSpacing);

            sprite.setScale({scale, scale});
            sprite.setPosition({x, y});

            // Label centred below thumbnail
            sf::Text label(AssetManager::getFont("default"), available[i].name);
            try {
                label.setCharacterSize(22);
                label.setFillColor(sf::Color(220, 220, 220));
                sf::FloatRect lb = label.getLocalBounds();
                label.setPosition({x + (thumbW - lb.size.x) / 2.0f, y + thumbH + 4.0f});
            } catch (...) {
            }

            _maps.push_back({mapId, available[i].name, sprite, label});
        } catch (const std::exception& e) {
            std::cerr << "Failed to load map thumbnail for map " << mapId << ": " << e.what() << std::endl;
        }
    }

    // Flush any stale events from the previous state
    while (_data->window.pollEvent().has_value())
        ;
}

void MapSelectorState::handleInput() {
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
            _data->machine.removeState();  // back to menu
            return;
        }
        if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>();
            mousePressed && mousePressed->button == sf::Mouse::Button::Left) {
            sf::Vector2f clickPos =
                _data->window.mapPixelToCoords({mousePressed->position.x, mousePressed->position.y});

            // Check back button
            if (_backButton && _backButton->getGlobalBounds().contains(clickPos)) {
                _data->machine.removeState();
                return;
            }

            // Check map thumbnails
            for (const auto& m : _maps) {
                if (m.thumbnail.getGlobalBounds().contains(clickPos)) {
                    _data->machine.addState(std::make_unique<GameState>(_data, m.id), false);
                    return;
                }
            }
        }
    }

    _lastMousePos = _data->window.mapPixelToCoords(sf::Mouse::getPosition(_data->window));

    if (_backButton) {
        _backButton->update(_lastMousePos);
        _backButton->resetClicked();
    }
}

void MapSelectorState::update(float /*dt*/) {
    // Intentionally empty – all SFML input calls MUST live in handleInput()
}

void MapSelectorState::draw(float dt) {
    if (_title)
        _data->window.draw(*_title);

    if (_backButton)
        _backButton->draw(_data->window);

    for (const auto& m : _maps) {
        _data->window.draw(m.thumbnail);
        _data->window.draw(m.label);
    }
}

void MapSelectorState::resume() {
    _data->window.setView(_data->getScaledView());
    buildLayout();
}
