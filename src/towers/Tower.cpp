#include "Tower.hpp"
#include "GameConfig.hpp"
#include <iostream>
#include <cmath>
#include <chrono>

// ============================================================
//  Static members
// ============================================================

sf::Texture Tower::_rangeOverlayTex;
bool Tower::_rangeOverlayLoaded = false;

void Tower::loadRangeOverlay() {
    if (_rangeOverlayLoaded)
        return;
    if (_rangeOverlayTex.loadFromFile("assets/UI/tower_attackradius_circle_overlay/1.png")) {
        _rangeOverlayTex.setSmooth(true);
        _rangeOverlayLoaded = true;
    } else {
        std::cerr << "Tower: failed to load range overlay texture" << std::endl;
    }
}

// ============================================================
//  Construction / destruction
// ============================================================

Tower::Tower() = default;

Tower::~Tower() {
    kill();
    join();
}

// ============================================================
//  Asset loading
// ============================================================

void Tower::loadAssets() {
    std::string dir = "assets/Towers/place_graphics/" + getPlaceAssetDir() + "/";
    int count = getPlaceFrameCount();
    _placeFrames.resize(count);

    for (int i = 0; i < count; ++i) {
        std::string path = dir + std::to_string(i + 1) + ".png";
        if (!_placeFrames[i].loadFromFile(path)) {
            std::cerr << "Tower: failed to load frame: " << path << std::endl;
        } else {
            _placeFrames[i].setSmooth(true);
        }
    }

    _assetsLoaded = true;
    loadRangeOverlay();
}

// ============================================================
//  Placement / lifecycle
// ============================================================

void Tower::place(sf::Vector2f pos) {
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _position = pos;
        _attackTimer = 0.0f;
    }

    _active.store(true);
    _stopRequested.store(false);

    _thread = std::thread(&Tower::attackLoop, this);
}

void Tower::kill() {
    _stopRequested.store(true);
    _active.store(false);
}

void Tower::join() {
    if (_thread.joinable()) {
        _thread.join();
    }
}

sf::Vector2f Tower::getPosition() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _position;
}

float Tower::getRotation() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _rotationDeg;
}

// ============================================================
//  Default attack loop (override in subclasses for real logic)
// ============================================================

void Tower::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    while (!_stopRequested.load() && _active.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;

        {
            std::lock_guard<std::mutex> lock(_mutex);
            _attackTimer += dt;
            if (_attackTimer >= getAttackSpeed()) {
                _attackTimer -= getAttackSpeed();
                // TODO: find closest bloon in range, deal damage
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}

// ============================================================
//  Rendering
// ============================================================

void Tower::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || _placeFrames.empty())
        return;

    std::lock_guard<std::mutex> lock(_mutex);

    // Use first frame as the idle sprite (frame 0 = base tier)
    sf::Sprite sprite(_placeFrames[0]);

    sf::Vector2u sz = _placeFrames[0].getSize();
    sprite.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
    sprite.setPosition(_position);

    // Scale the tower sprite down to a reasonable in-game size
    float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);
    float desiredH = getDrawSize() * displayScale;
    float scale = desiredH / static_cast<float>(sz.y);
    sprite.setScale({scale, scale});

    sprite.setRotation(sf::degrees(_rotationDeg + getRotationOffset()));

    window.draw(sprite);
}

void Tower::drawRange(sf::RenderWindow& window) const {
    if (!_rangeOverlayLoaded)
        return;

    std::lock_guard<std::mutex> lock(_mutex);

    float range = getEffectiveRange();
    float diameter = range * 2.0f;

    sf::Sprite circle(_rangeOverlayTex);

    sf::Vector2u sz = _rangeOverlayTex.getSize();
    circle.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
    circle.setPosition(_position);

    float scaleX = diameter / static_cast<float>(sz.x);
    float scaleY = diameter / static_cast<float>(sz.y);
    circle.setScale({scaleX, scaleY});
    circle.setColor(sf::Color(255, 255, 255, 80));

    window.draw(circle);
}

void Tower::drawPlacementPreview(sf::RenderWindow& window, sf::Vector2f pos, bool validPlacement) const {
    if (!_assetsLoaded || _placeFrames.empty())
        return;

    // --- draw range circle at cursor ---
    if (_rangeOverlayLoaded) {
        float range = getEffectiveRange();
        float diameter = range * 2.0f;

        sf::Sprite circle(_rangeOverlayTex);

        sf::Vector2u csz = _rangeOverlayTex.getSize();
        circle.setOrigin({csz.x / 2.0f, csz.y / 2.0f});
        circle.setPosition(pos);

        float sc = diameter / static_cast<float>(csz.x);
        circle.setScale({sc, sc});
        circle.setColor(validPlacement ? sf::Color(0, 255, 0, 60) : sf::Color(255, 0, 0, 60));
        window.draw(circle);
    }

    // --- draw tower sprite ghost at cursor ---
    sf::Sprite ghost(_placeFrames[0]);

    sf::Vector2u sz = _placeFrames[0].getSize();
    ghost.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
    ghost.setPosition(pos);

    float desiredH = 50.0f;
    float scale = desiredH / static_cast<float>(sz.y);
    ghost.setScale({scale, scale});

    ghost.setColor(validPlacement ? sf::Color(100, 255, 100, 180) : sf::Color(255, 100, 100, 180));

    window.draw(ghost);
}
