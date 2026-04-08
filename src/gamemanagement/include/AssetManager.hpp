#pragma once

#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <memory>

/**
 * @class AssetManager
 * @brief Centralized asset loading and management
 *
 * Loads and caches textures and fonts to avoid loading duplicates.
 * Thread-safe for reading (not for loading).
 */
class AssetManager {
public:
    /**
     * @brief Load a texture and cache it
     * @param name Identifier for the texture
     * @param path Path to the texture file
     * @return Reference to the loaded texture
     */
    static sf::Texture& loadTexture(const std::string& name, const std::string& path);

    /**
     * @brief Get a previously loaded texture
     * @param name Identifier of the texture
     * @return Reference to the texture
     * @throws std::out_of_range if texture not found
     */
    static sf::Texture& getTexture(const std::string& name);

    /**
     * @brief Load a font and cache it
     * @param name Identifier for the font
     * @param path Path to the font file
     * @return Reference to the loaded font
     */
    static sf::Font& loadFont(const std::string& name, const std::string& path);

    /**
     * @brief Get a previously loaded font
     * @param name Identifier of the font
     * @return Reference to the font
     * @throws std::out_of_range if font not found
     */
    static sf::Font& getFont(const std::string& name);

    /**
     * @brief Clear all cached assets
     */
    static void clear();

private:
    static std::map<std::string, std::unique_ptr<sf::Texture>> _textures;
    static std::map<std::string, std::unique_ptr<sf::Font>> _fonts;
};
