#include "Slider.hpp"
#include <cmath>
#include <sstream>
#include <iomanip>

Slider::Slider(sf::Vector2f position, sf::Vector2f size, const std::vector<float>& values, const sf::Font& font)
    : _values(values)
    , _position(position)
    , _size(size)
    , _font(font)
    , _valueText(font) {
    // Track (horizontal bar)
    _track.setPosition(position);
    _track.setSize(size);
    _track.setFillColor(sf::Color(60, 60, 80));
    _track.setOutlineColor(sf::Color(100, 100, 120));
    _track.setOutlineThickness(2.0f);

    // Handle (draggable knob)
    float handleWidth = 20.0f;
    float handleHeight = size.y + 10.0f;
    _handle.setSize({handleWidth, handleHeight});
    _handle.setFillColor(sf::Color(150, 150, 180));
    _handle.setOutlineColor(sf::Color::White);
    _handle.setOutlineThickness(1.0f);
    _handle.setOrigin({handleWidth / 2.0f, handleHeight / 2.0f});

    // Value text
    _valueText.setCharacterSize(16);
    _valueText.setFillColor(sf::Color::White);

    updateHandlePosition();
}

void Slider::update(const sf::Vector2f& mousePos, bool mouseDown) {
    sf::FloatRect trackBounds = _track.getGlobalBounds();
    sf::FloatRect handleBounds = _handle.getGlobalBounds();

    // Start dragging if clicking on handle or track
    if (mouseDown && !_dragging) {
        if (handleBounds.contains(mousePos) || trackBounds.contains(mousePos)) {
            _dragging = true;
        }
    }

    if (!mouseDown) {
        _dragging = false;
    }

    if (_dragging) {
        // Calculate normalized position [0, 1]
        float normalizedX = (mousePos.x - _position.x) / _size.x;
        normalizedX = std::max(0.0f, std::min(1.0f, normalizedX));

        int newIndex = findClosestIndex(normalizedX);
        if (newIndex != _currentIndex) {
            _currentIndex = newIndex;
            _changed = true;
            updateHandlePosition();
        }
    }
}

void Slider::draw(sf::RenderWindow& window) {
    // Draw tick marks for each value
    for (size_t i = 0; i < _values.size(); ++i) {
        float t = (_values.size() > 1) ? static_cast<float>(i) / static_cast<float>(_values.size() - 1) : 0.5f;
        float x = _position.x + t * _size.x;

        sf::RectangleShape tick({2.0f, _size.y * 0.6f});
        tick.setFillColor(sf::Color(100, 100, 120));
        tick.setPosition({x - 1.0f, _position.y + _size.y * 0.2f});
        window.draw(tick);
    }

    window.draw(_track);
    window.draw(_handle);
    window.draw(_valueText);
}

void Slider::setValue(float value) {
    for (size_t i = 0; i < _values.size(); ++i) {
        if (std::abs(_values[i] - value) < 0.01f) {
            _currentIndex = static_cast<int>(i);
            updateHandlePosition();
            return;
        }
    }
    // Default to first value if not found
    _currentIndex = 0;
    updateHandlePosition();
}

void Slider::updateHandlePosition() {
    float t = (_values.size() > 1) ? static_cast<float>(_currentIndex) / static_cast<float>(_values.size() - 1) : 0.5f;
    float handleX = _position.x + t * _size.x;
    float handleY = _position.y + _size.y / 2.0f;
    _handle.setPosition({handleX, handleY});

    // Update value text
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(2) << _values[_currentIndex] << "x";
    _valueText.setString(ss.str());

    sf::FloatRect textBounds = _valueText.getLocalBounds();
    _valueText.setPosition({_position.x + _size.x + 15.0f, _position.y + (_size.y - textBounds.size.y) / 2.0f - 3.0f});
}

int Slider::findClosestIndex(float normalizedX) const {
    if (_values.size() <= 1)
        return 0;

    int closestIndex = 0;
    float closestDist = std::abs(normalizedX - 0.0f);

    for (size_t i = 1; i < _values.size(); ++i) {
        float t = static_cast<float>(i) / static_cast<float>(_values.size() - 1);
        float dist = std::abs(normalizedX - t);
        if (dist < closestDist) {
            closestDist = dist;
            closestIndex = static_cast<int>(i);
        }
    }
    return closestIndex;
}
