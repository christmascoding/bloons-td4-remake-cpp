#include "Map.hpp"
#include "AssetManager.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

Map::Map(int mapId) : _mapId(mapId) {}

void Map::load() {
    std::string mapPath = "assets/Maps/maps_fullView/" + std::to_string(_mapId) + ".png";
    std::string hitMapPath = "assets/Maps/hit_maps/" + std::to_string(_mapId) + ".png";
    std::string routePath = "assets/Maps/routes/" + std::to_string(_mapId) + ".csv";

    // --- Visual map texture ---
    try {
        sf::Texture& tex = AssetManager::loadTexture("map_" + std::to_string(_mapId), mapPath);
        _sprite.emplace(tex);
    } catch (const std::exception& e) {
        std::cerr << "Error loading map texture: " << e.what() << std::endl;
    }

    // --- Hit map (used for placement checks) ---
    if (_hitMap.loadFromFile(hitMapPath)) {
        _hitMapLoaded = true;
    } else {
        std::cerr << "Failed to load hit map: " << hitMapPath << std::endl;
    }

    // --- Waypoints from CSV ---
    std::ifstream file(routePath);
    if (!file.is_open()) {
        std::cerr << "Failed to load route CSV: " << routePath << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        // Skip empty lines and comments
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream ss(line);
        std::string xStr, yStr;

        if (std::getline(ss, xStr, ',') && std::getline(ss, yStr)) {
            try {
                _waypoints.emplace_back(std::stof(xStr), std::stof(yStr));
            } catch (...) {
                std::cerr << "Error parsing waypoint: " << line << std::endl;
            }
        }
    }

    std::cout << "Map " << _mapId << " loaded: " << _waypoints.size() << " waypoints" << std::endl;
}

void Map::setDisplayRect(const sf::FloatRect& rect) {
    _displayRect = rect;
}

void Map::draw(sf::RenderWindow& window) {
    if (!_sprite)
        return;

    const sf::Texture& tex = _sprite->getTexture();
    sf::Vector2u imgSize = tex.getSize();
    float scaleX = _displayRect.size.x / static_cast<float>(imgSize.x);
    float scaleY = _displayRect.size.y / static_cast<float>(imgSize.y);

    _sprite->setPosition(_displayRect.position);
    _sprite->setScale({scaleX, scaleY});
    window.draw(*_sprite);
}

const std::vector<sf::Vector2f>& Map::getWaypoints() const {
    return _waypoints;
}

std::vector<sf::Vector2f> Map::getScaledWaypoints() const {
    if (!_sprite || _waypoints.empty())
        return {};

    const sf::Texture& tex = _sprite->getTexture();
    sf::Vector2u imgSize = tex.getSize();
    float scaleX = _displayRect.size.x / static_cast<float>(imgSize.x);
    float scaleY = _displayRect.size.y / static_cast<float>(imgSize.y);

    std::vector<sf::Vector2f> scaled;
    scaled.reserve(_waypoints.size());
    for (const auto& wp : _waypoints) {
        scaled.emplace_back(_displayRect.position.x + wp.x * scaleX, _displayRect.position.y + wp.y * scaleY);
    }
    return scaled;
}

sf::Vector2u Map::getMapSize() const {
    if (!_sprite)
        return {0, 0};
    return _sprite->getTexture().getSize();
}

// ---- Hit-map helpers ----

sf::Vector2i Map::windowToHitMap(float windowX, float windowY) const {
    if (!_hitMapLoaded || !_sprite)
        return {-1, -1};

    // Convert window coord → normalised [0,1] within display rect
    float normX = (windowX - _displayRect.position.x) / _displayRect.size.x;
    float normY = (windowY - _displayRect.position.y) / _displayRect.size.y;

    if (normX < 0 || normX > 1 || normY < 0 || normY > 1)
        return {-1, -1};

    // Map into hit-map pixel space
    int hmX = static_cast<int>(normX * _hitMap.getSize().x);
    int hmY = static_cast<int>(normY * _hitMap.getSize().y);
    hmX = std::min(hmX, static_cast<int>(_hitMap.getSize().x) - 1);
    hmY = std::min(hmY, static_cast<int>(_hitMap.getSize().y) - 1);
    return {hmX, hmY};
}

bool Map::isLand(float windowX, float windowY) const {
    sf::Vector2i hm = windowToHitMap(windowX, windowY);
    if (hm.x < 0)
        return false;

    sf::Color c = _hitMap.getPixel(sf::Vector2u(static_cast<unsigned>(hm.x), static_cast<unsigned>(hm.y)));
    // Red (path/blocked) and blue (water) are non-land; everything else is placeable land.
    bool isBlocked = c.r > 150 && c.g < 100 && c.b < 100;
    bool isWaterPx = c.b > 150 && c.r < 100 && c.g < 100;
    return !isBlocked && !isWaterPx;
}

bool Map::isWater(float windowX, float windowY) const {
    sf::Vector2i hm = windowToHitMap(windowX, windowY);
    if (hm.x < 0)
        return false;

    sf::Color c = _hitMap.getPixel(sf::Vector2u(static_cast<unsigned>(hm.x), static_cast<unsigned>(hm.y)));
    // Blue channel dominant → water placement zone
    return c.b > 150 && c.r < 100 && c.g < 100 && c.a > 50;
}

bool Map::isPlaceable(float windowX, float windowY) const {
    return isLand(windowX, windowY) || isWater(windowX, windowY);
}