#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <optional>

/**
 * @struct TowerInfo
 * @brief Static data describing a tower type
 */
struct TowerInfo {
    std::string name;
    int cost;
    std::string buttonAssetDir;  // folder under assets/UI/tower_menu_buttons/
    std::string placeAssetDir;   // folder under assets/Towers/place_graphics/
};

/**
 * @class TowerButton
 * @brief A sprite-based button that displays a tower icon in the sidebar
 *
 * Loads three PNG frames from the asset folder (normal / hover / pressed)
 * and switches between them based on mouse interaction.
 *
 * Thread safety: setState() / getState() are lightweight and expected to be
 * called from the UI thread.  draw() is called from the render thread.
 * The class itself is not internally locked – the owning GameHUD is
 * responsible for synchronisation via its mutex.
 */
class TowerButton {
public:
    enum class BtnState { Normal, Hovered, Pressed, Disabled };

    TowerButton() : _sprite(_texNormal) {}

    /**
     * @brief Configure the button (must call before loadAssets / draw)
     * @param info   Tower metadata
     * @param pos    Top-left position in window coordinates
     * @param size   Desired display size (sprite will be scaled)
     */
    void init(const TowerInfo& info, sf::Vector2f pos, sf::Vector2f size);

    /**
     * @brief Load the three state textures from disk
     * @param basePath  e.g. "../assets/UI/tower_menu_buttons/"
     */
    void loadAssets(const std::string& basePath);

    // --- state ---
    void setState(BtnState s);
    BtnState getState() const { return _state; }

    void setUnlocked(bool unlocked) { _unlocked = unlocked; }
    bool isUnlocked() const { return _unlocked; }

    bool contains(const sf::Vector2f& point) const;

    // --- rendering ---
    void draw(sf::RenderWindow& window) const;

    // --- accessors ---
    const TowerInfo& getInfo() const { return _info; }

private:
    void applyTexture() const;

    TowerInfo _info;
    sf::Texture _texNormal;
    sf::Texture _texHover;
    sf::Texture _texPressed;
    mutable std::optional<sf::Sprite> _sprite;  // mutable so draw() can update transform
    sf::Vector2f _position{0, 0};
    sf::Vector2f _size{85, 60};
    BtnState _state = BtnState::Normal;
    bool _unlocked = false;
    bool _loaded = false;
};
