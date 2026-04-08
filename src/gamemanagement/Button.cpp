#include "Button.hpp"
#include <iostream>

Button::Button(sf::Vector2f position, sf::Vector2f size, const std::string& label, const sf::Font& font)
    : _idleColor(70, 70, 70)
    , _hoverColor(100, 100, 100)
    , _pressColor(50, 50, 50)
    , _text(font, label, 20) {
    _shape.setPosition(position);
    _shape.setSize(size);
    _shape.setFillColor(_idleColor);

    _text.setFillColor(sf::Color::White);

    // Center text in button
    sf::FloatRect textBounds = _text.getLocalBounds();
    _text.setPosition(
        {position.x + (size.x - textBounds.size.x) / 2.0f, position.y + (size.y - textBounds.size.y) / 2.0f - 5.0f});
}

void Button::update(const sf::Vector2f& mousePos) {
    sf::FloatRect bounds = _shape.getGlobalBounds();
    _isHovering = bounds.contains(mousePos);

    if (_isHovering && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
        _shape.setFillColor(_pressColor);
        if (!_isPressed) {
            _isClicked = true;
            _isPressed = true;
        }
    } else {
        _isPressed = false;
        if (_isHovering) {
            _shape.setFillColor(_hoverColor);
        } else {
            _shape.setFillColor(_idleColor);
        }
    }
}

void Button::setText(const std::string& label) {
    _text.setString(label);
    // Re-centre text inside the button
    sf::FloatRect textBounds = _text.getLocalBounds();
    sf::Vector2f pos = _shape.getPosition();
    sf::Vector2f size = _shape.getSize();
    _text.setPosition(
        {pos.x + (size.x - textBounds.size.x) / 2.0f, pos.y + (size.y - textBounds.size.y) / 2.0f - 5.0f});
}

void Button::draw(sf::RenderWindow& window) {
    window.draw(_shape);
    window.draw(_text);
}
