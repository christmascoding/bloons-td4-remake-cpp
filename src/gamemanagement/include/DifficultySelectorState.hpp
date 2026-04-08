#pragma once

#include "State.hpp"
#include "Game.hpp"
#include "Button.hpp"
#include <SFML/Graphics.hpp>
#include <array>
#include <memory>
#include <optional>

/**
 * @class DifficultySelectorState
 * @brief Difficulty selection screen shown before map selection.
 *
 * Displays three difficulty icons (Beginner / Intermediate / Advanced)
 * with a label under each.  Clicking one stores the difficulty in
 * GameSettings / GameConfig and transitions to MapSelectorState.
 *
 * Asset paths (first frame of each labelled folder):
 *   assets/Misc/difficultyIcon_Beginner/1.png
 *   assets/Misc/difficultyIcon_Intermediate/1.png
 *   assets/Misc/difficultyIcon_Advanced/1.png
 */
class DifficultySelectorState : public State {
public:
    explicit DifficultySelectorState(GameDataRef data);
    ~DifficultySelectorState() override = default;

    void init() override;
    void handleInput() override;
    void update(float) override {}
    void draw(float) override;
    void pause() override {}
    void resume() override;

private:
    struct DiffOption {
        Difficulty difficulty;
        float costMultiplier;
        std::string label;  ///< display name
        std::string desc;   ///< short flavour line
        sf::Texture iconTex;
        sf::FloatRect hitRect;  ///< click / hover area (card bounds)
        bool hovered = false;
    };

    void buildLayout();

    GameDataRef _data;
    std::array<DiffOption, 3> _options;
    std::optional<sf::Text> _title;
    std::unique_ptr<Button> _backButton;
    bool _built = false;
    bool _skipClick = false;  ///< ignore first click after resume
    sf::Vector2f _mousePos{};
};
