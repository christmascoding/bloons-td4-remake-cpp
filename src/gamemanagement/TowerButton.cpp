#include "TowerButton.hpp"
#include <iostream>

// ============================================================
//  Initialisation
// ============================================================

void TowerButton::init(const TowerInfo& info, sf::Vector2f pos, sf::Vector2f size) {
    _info = info;
    _position = pos;
    _size = size;
}

void TowerButton::loadAssets(const std::string& basePath) {
    std::string dir = basePath + _info.buttonAssetDir + "/";

    bool ok = true;
    if (!_texNormal.loadFromFile(dir + "1.png"))
        ok = false;
    if (!_texHover.loadFromFile(dir + "2.png"))
        ok = false;
    if (!_texPressed.loadFromFile(dir + "3.png"))
        ok = false;

    if (!ok) {
        std::cerr << "TowerButton: failed to load some textures from " << dir << std::endl;
    }

    _texNormal.setSmooth(true);
    _texHover.setSmooth(true);
    _texPressed.setSmooth(true);

    _loaded = true;
}

// ============================================================
//  State
// ============================================================

void TowerButton::setState(BtnState s) {
    _state = s;
}

bool TowerButton::contains(const sf::Vector2f& point) const {
    sf::FloatRect rect(_position, _size);
    return rect.contains(point);
}

// ============================================================
//  Drawing
// ============================================================

void TowerButton::applyTexture() const {
    if (!_sprite) {
        _sprite.emplace(_texNormal);
    }

    if (!_unlocked) {
        // Locked tower – always show the question-mark / locked frame (1.png)
        _sprite->setTexture(_texNormal, true);
        return;
    }
    // Unlocked: 2.png = normal icon, 3.png = highlighted
    switch (_state) {
        case BtnState::Hovered:
            _sprite->setTexture(_texPressed, true);
            break;
        case BtnState::Pressed:
            _sprite->setTexture(_texPressed, true);
            break;
        case BtnState::Disabled:
            _sprite->setTexture(_texHover, true);
            break;
        default:
            _sprite->setTexture(_texHover, true);
            break;
    }
}

void TowerButton::draw(sf::RenderWindow& window) const {
    if (!_loaded)
        return;

    applyTexture();

    if (!_sprite)
        return;

    // Scale sprite to fit _size
    const sf::Texture& texture = _sprite->getTexture();
    sf::Vector2u texSize = texture.getSize();
    if (texSize.x == 0 || texSize.y == 0)
        return;

    float scaleX = _size.x / static_cast<float>(texSize.x);
    float scaleY = _size.y / static_cast<float>(texSize.y);
    float scale = std::min(scaleX, scaleY);  // preserve aspect ratio

    _sprite->setScale({scale, scale});

    // Centre within the allocated slot
    float drawW = texSize.x * scale;
    float drawH = texSize.y * scale;
    float offX = (_size.x - drawW) / 2.0f;
    float offY = (_size.y - drawH) / 2.0f;

    _sprite->setPosition({_position.x + offX, _position.y + offY});
    window.draw(*_sprite);
}
