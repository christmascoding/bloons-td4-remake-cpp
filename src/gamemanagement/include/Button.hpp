#pragma once

#include <SFML/Graphics.hpp>
#include <functional>
#include <string>

/**
 * @class Button
 * @brief Reusable UI button component with hover and click detection
 *
 * Features:
 * - Customizable position, size, and colors
 * - Hover effects
 * - Click callback support
 * - Text label support
 */
class Button {
public:
    /**
     * @brief Construct a button
     * @param position Button position
     * @param size Button dimensions
     * @param label Text to display
     * @param font SFML font for the label
     */
    Button(sf::Vector2f position, sf::Vector2f size, const std::string& label, const sf::Font& font);

    /**
     * @brief Update button state (hover detection, etc)
     * @param mousePos Current mouse position
     */
    void update(const sf::Vector2f& mousePos);

    /**
     * @brief Draw the button
     * @param window Target render window
     */
    void draw(sf::RenderWindow& window);

    /**
     * @brief Check if button was clicked
     * @return true if clicked in this frame
     */
    bool isClicked() const { return _isClicked; }

    /**
     * @brief Reset clicked state (call once per frame after checking clicks)
     */
    void resetClicked() { _isClicked = false; }

    /**
     * @brief Check if mouse is currently hovering over button
     * @return true if hovering
     */
    bool isHovering() const { return _isHovering; }

    /**
     * @brief Set the color when button is idle
     */
    void setIdleColor(const sf::Color& color) { _idleColor = color; }

    /**
     * @brief Set the color when button is hovered
     */
    void setHoverColor(const sf::Color& color) { _hoverColor = color; }

    /**
     * @brief Set the color when button is pressed
     */
    void setPressColor(const sf::Color& color) { _pressColor = color; }

    /**
     * @brief Set text color
     */
    void setTextColor(const sf::Color& color) { _text.setFillColor(color); }

    /**
     * @brief Update the button label text (re-centres automatically)
     */
    void setText(const std::string& label);

    /**
     * @brief Get the button's bounding rectangle (for external hit-testing)
     */
    sf::FloatRect getGlobalBounds() const { return _shape.getGlobalBounds(); }

private:
    sf::RectangleShape _shape;
    sf::Color _idleColor;
    sf::Color _hoverColor;
    sf::Color _pressColor;
    sf::Text _text;
    bool _isHovering = false;
    bool _isClicked = false;
    bool _isPressed = false;
};
