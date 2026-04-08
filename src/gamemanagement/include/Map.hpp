#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <optional>

/**
 * @class Map
 * @brief Represents a game map with visual, hit-test, and path data
 *
 * Loads:
 *  - Visual map image from assets/Maps/maps_fullView/<id>.png
 *  - Hit map from assets/Maps/hit_maps/<id>.png (transparent=land, red=blocked, blue=water)
 *  - Bloon path waypoints from assets/Maps/routes/<id>.csv
 *
 * The map is rendered scaled to fit the play area of the window.
 * All waypoint coordinates in the CSV are relative to the original map image
 * and are automatically scaled when queried.
 */
class Map {
public:
    explicit Map(int mapId);

    /// Load texture, hit map, and waypoints from disk
    void load();

    /// Set the display area in the window (call before draw / getScaledWaypoints)
    void setDisplayRect(const sf::FloatRect& rect);

    /// Draw the map scaled into the current display rect
    void draw(sf::RenderWindow& window);

    /// Raw waypoints in map-image pixel coordinates
    const std::vector<sf::Vector2f>& getWaypoints() const;

    /// Waypoints transformed to current window coordinates
    std::vector<sf::Vector2f> getScaledWaypoints() const;

    /// Check placement validity at a *window* coordinate
    bool isLand(float windowX, float windowY) const;
    bool isWater(float windowX, float windowY) const;
    bool isPlaceable(float windowX, float windowY) const;

    /// Map image original size
    sf::Vector2u getMapSize() const;

    /// Current display rectangle
    const sf::FloatRect& getDisplayRect() const { return _displayRect; }

    int getMapId() const { return _mapId; }

private:
    /// Convert a window coordinate to hit-map pixel coordinate
    sf::Vector2i windowToHitMap(float windowX, float windowY) const;

    int _mapId;
    std::optional<sf::Sprite> _sprite;
    sf::Image _hitMap;
    bool _hitMapLoaded = false;
    std::vector<sf::Vector2f> _waypoints;  // in map-image coords

    sf::FloatRect _displayRect{{0.0f, 0.0f}, {640.0f, 640.0f}};  // default
};