#include "AssetManager.hpp"
#include <stdexcept>
#include <iostream>

std::map<std::string, std::unique_ptr<sf::Texture>> AssetManager::_textures;
std::map<std::string, std::unique_ptr<sf::Font>> AssetManager::_fonts;

sf::Texture& AssetManager::loadTexture(const std::string& name, const std::string& path) {
    if (_textures.find(name) != _textures.end()) {
        return *_textures[name];
    }

    auto texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(path)) {
        throw std::runtime_error("Failed to load texture: " + path);
    }

    auto& ref = *texture;
    _textures[name] = std::move(texture);
    return ref;
}

sf::Texture& AssetManager::getTexture(const std::string& name) {
    if (_textures.find(name) == _textures.end()) {
        throw std::out_of_range("Texture not found: " + name);
    }
    return *_textures[name];
}

sf::Font& AssetManager::loadFont(const std::string& name, const std::string& path) {
    if (_fonts.find(name) != _fonts.end()) {
        return *_fonts[name];
    }

    auto font = std::make_unique<sf::Font>();
    if (!font->openFromFile(path)) {
        throw std::runtime_error("Failed to load font: " + path);
    }

    auto& ref = *font;
    _fonts[name] = std::move(font);
    return ref;
}

sf::Font& AssetManager::getFont(const std::string& name) {
    if (_fonts.find(name) == _fonts.end()) {
        throw std::out_of_range("Font not found: " + name);
    }
    return *_fonts[name];
}

void AssetManager::clear() {
    _textures.clear();
    _fonts.clear();
}
