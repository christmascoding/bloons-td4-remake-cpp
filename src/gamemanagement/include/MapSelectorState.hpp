#pragma once

#include "State.hpp"
#include "Button.hpp"
#include "Game.hpp"
#include <vector>
#include <string>
#include <optional>

/**
 * @class MapSelectorState
 * @brief Allows the player to pick a map before starting the game
 *
 * Displays map thumbnails. Clicking one transitions to GameState.
 */
class MapSelectorState : public State {
public:
    explicit MapSelectorState(GameDataRef data);
    ~MapSelectorState() override = default;

    void init() override;
    void handleInput() override;
    void update(float dt) override;
    void draw(float dt) override;
    void pause() override {}
    void resume() override;

private:
    void buildLayout();

    GameDataRef _data;

    // Map thumbnails
    struct MapEntry {
        int id;
        std::string name;
        sf::Sprite thumbnail;
        sf::Text label;
    };
    std::vector<MapEntry> _maps;

    std::optional<sf::Text> _title;
    std::unique_ptr<Button> _backButton;
    sf::Vector2f _lastMousePos;
};