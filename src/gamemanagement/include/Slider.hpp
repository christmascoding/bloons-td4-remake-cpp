#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

/**
 * @class Slider
 * @brief UI component for selecting from discrete values
 *
 * Features:
 * - Horizontal track with draggable handle
 * - Snaps to discrete preset values
 * - Displays current value as text
 */
class Slider {
public:
    /**
     * @brief Construct a slider
     * @param position Top-left position
     * @param size Width and height of the track area
     * @param values Vector of allowed values (e.g., {1.0, 1.5, 2.0})
     * @param font Font for value label
     */
    Slider(sf::Vector2f position, sf::Vector2f size, const std::vector<float>& values, const sf::Font& font);

    void update(const sf::Vector2f& mousePos, bool mouseDown);
    void draw(sf::RenderWindow& window);

    void setValue(float value);
    float getValue() const { return _values[_currentIndex]; }
    int getIndex() const { return _currentIndex; }

    bool wasChanged() const { return _changed; }
    void resetChanged() { _changed = false; }

    sf::FloatRect getGlobalBounds() const { return _track.getGlobalBounds(); }

private:
    void updateHandlePosition();
    int findClosestIndex(float normalizedX) const;

    sf::RectangleShape _track;
    sf::RectangleShape _handle;
    const sf::Font& _font;
    sf::Text _valueText;

    std::vector<float> _values;
    int _currentIndex = 0;

    bool _dragging = false;
    bool _changed = false;

    sf::Vector2f _position;
    sf::Vector2f _size;
};
