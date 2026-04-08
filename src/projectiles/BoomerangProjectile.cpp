#include "BoomerangProjectile.hpp"
#include "BloonManager.hpp"
#include "Bloon.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <limits>
#include <thread>
#include <unordered_set>

static constexpr float PI = 3.14159265f;

namespace {
float lengthSq(const sf::Vector2f& v) {
    return v.x * v.x + v.y * v.y;
}

float pointSegmentDistance(const sf::Vector2f& p, const sf::Vector2f& a, const sf::Vector2f& b) {
    sf::Vector2f ab = b - a;
    const float abLenSq = lengthSq(ab);
    if (abLenSq <= std::numeric_limits<float>::epsilon()) {
        return std::sqrt(lengthSq(p - a));
    }

    const float t = std::clamp(((p.x - a.x) * ab.x + (p.y - a.y) * ab.y) / abLenSq, 0.0f, 1.0f);
    sf::Vector2f closest = a + ab * t;
    return std::sqrt(lengthSq(p - closest));
}

sf::Vector2f rotateVector(const sf::Vector2f& v, float radians) {
    const float c = std::cos(radians);
    const float s = std::sin(radians);
    return {v.x * c - v.y * s, v.x * s + v.y * c};
}
}  // namespace

void BoomerangProjectile::loadAnimFrames() {
    if (_assetsLoaded)
        return;

    if (_singleFrameMode) {
        _frameCount = 1;
        _animFrames.resize(1);
        _frameHitOffsets.assign(1, sf::Vector2f{0.0f, 0.0f});
        _frameHitRadii.assign(1, getHitRadius());

        const std::string path = getAssetPath();
        if (!_animFrames[0].loadFromFile(path)) {
            std::cerr << "BoomerangProjectile: failed to load frame " << path << std::endl;
        } else {
            _animFrames[0].setSmooth(true);
            _texture = _animFrames[0];
        }

        _assetsLoaded = true;
        return;
    }

    const std::string dir = "assets/Projectiles/Boomerang/";
    _frameCount = 25;
    _animFrames.resize(_frameCount);
    _frameHitOffsets.assign(_frameCount, sf::Vector2f{0.0f, 0.0f});
    _frameHitRadii.assign(_frameCount, getHitRadius());

    for (int i = 0; i < _frameCount; ++i) {
        const std::string path = dir + std::to_string(i + 1) + ".png";
        if (!_animFrames[i].loadFromFile(path)) {
            std::cerr << "BoomerangProjectile: failed to load frame " << path << std::endl;
            continue;
        }

        sf::Image img = _animFrames[i].copyToImage();
        const sf::Vector2u sz = img.getSize();
        if (sz.x == 0 || sz.y == 0)
            continue;

        // Derive local hit anchor from non-transparent pixels so collision follows artwork motion.
        double sumX = 0.0;
        double sumY = 0.0;
        std::size_t count = 0;

        for (unsigned int y = 0; y < sz.y; ++y) {
            for (unsigned int x = 0; x < sz.x; ++x) {
                if (img.getPixel({x, y}).a > 20) {
                    sumX += static_cast<double>(x);
                    sumY += static_cast<double>(y);
                    ++count;
                }
            }
        }

        if (count == 0) {
            continue;
        }

        const float cx = static_cast<float>(sumX / static_cast<double>(count));
        const float cy = static_cast<float>(sumY / static_cast<double>(count));
        const sf::Vector2f center{static_cast<float>(sz.x) * 0.5f, static_cast<float>(sz.y) * 0.5f};
        const sf::Vector2f offset{cx - center.x, cy - center.y};
        _frameHitOffsets[i] = offset;

        float maxR = 0.0f;
        for (unsigned int y = 0; y < sz.y; ++y) {
            for (unsigned int x = 0; x < sz.x; ++x) {
                if (img.getPixel({x, y}).a > 20) {
                    const float dx = static_cast<float>(x) - cx;
                    const float dy = static_cast<float>(y) - cy;
                    maxR = std::max(maxR, std::sqrt(dx * dx + dy * dy));
                }
            }
        }

        _frameHitRadii[i] = std::max(getHitRadius(), maxR * 0.18f);
    }

    if (_frameCount > 0) {
        _texture = _animFrames[0];
    }

    _assetsLoaded = true;
}

void BoomerangProjectile::launchBoomerang(sf::Vector2f from, sf::Vector2f targetPos, float angleDeg,
                                          sf::Vector2f origin) {
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _origin = origin;
        _targetPos = targetPos;
        _launchAngle = angleDeg * PI / 180.0f;
        _angleDeg = angleDeg;
        _currentFrame = 0;
        _flightDuration = std::max(0.08f, getAnimDuration());
        _position = from;
    }

    _finished.store(false);
    _stopRequested.store(false);

    _thread = std::thread(&BoomerangProjectile::flightLoop, this);
}

void BoomerangProjectile::flightLoop() {
    try {
        std::unordered_set<void*> hitThisFlight;
        auto start = std::chrono::steady_clock::now();
        int pierceRemaining = std::max(1, getPierceCount());

        sf::Vector2f origin, targetPos;
        float launchAngleRad, duration;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            origin = _origin;
            targetPos = _targetPos;
            launchAngleRad = _launchAngle;
            duration = _flightDuration;
        }

        sf::Vector2f dir = targetPos - origin;
        float dirLen = std::sqrt(lengthSq(dir));
        if (dirLen < 10.0f) {
            dir = sf::Vector2f(std::cos(launchAngleRad), std::sin(launchAngleRad)) * 140.0f;
            dirLen = 140.0f;
        }
        const sf::Vector2f dirN = dir / dirLen;
        const sf::Vector2f perp{-dirN.y, dirN.x};
        const float arcHeight = std::clamp(dirLen * 0.30f, 18.0f, 60.0f);
        const float circleRadius = std::clamp(dirLen * 0.675f, 52.5f, 142.5f);

        while (!_stopRequested.load() && !_finished.load()) {
            auto now = std::chrono::steady_clock::now();
            const float elapsed = std::chrono::duration<float>(now - start).count();
            const float tNorm = std::clamp((elapsed * GameConfig::instance().getSpeedMultiplier()) / duration, 0.0f, 1.0f);

            if (tNorm >= 1.0f) {
                std::lock_guard<std::mutex> lock(_mutex);
                _position = origin;
                _finished.store(true);
                break;
            }

            const int frameIndex = _singleFrameMode
                                       ? 0
                                       : std::clamp(static_cast<int>(tNorm * static_cast<float>(_frameCount)),
                                                    0,
                                                    std::max(0, _frameCount - 1));

            sf::Vector2f worldPos;
            if (_singleFrameMode) {
                // One-way arc: flies toward target with a slight curved arc, no return.
                // Travels from origin to targetPos over the full animation duration.
                const float side = std::sin(tNorm * PI) * arcHeight;
                worldPos = origin + dir * tNorm + perp * side;
            } else {
                // Legacy animated path.
                const float u = (tNorm <= 0.5f) ? (tNorm * 2.0f) : (2.0f - 2.0f * tNorm);
                const float side = std::sin(u * PI) * arcHeight;
                worldPos = origin + dir * u + perp * side;
            }

            float effectiveHitRadius = getHitRadius();
            {
                std::lock_guard<std::mutex> lock(_mutex);
                _currentFrame = frameIndex;
                _position = worldPos;
                _angleDeg = tNorm * 1080.0f + (launchAngleRad * 180.0f / PI);

                if (!_frameHitRadii.empty()) {
                    effectiveHitRadius = std::max(getHitRadius(), _frameHitRadii[frameIndex]);
                }
            }

            if (_bloonManager) {
                auto candidates = _bloonManager->getBloonsInRange(worldPos, effectiveHitRadius);
                for (auto& bloon : candidates) {
                    if (!bloon || !bloon->isAlive())
                        continue;
                    if (!canHitFrozen() && bloon->isFrozen())
                        continue;

                    void* id = static_cast<void*>(bloon.get());
                    if (hitThisFlight.find(id) != hitThisFlight.end())
                        continue;

                    bloon->takeDamage(getDamage(), getLayerPenetration());
                    onHit(bloon);
                    hitThisFlight.insert(id);
                    --pierceRemaining;
                    if (pierceRemaining <= 0) {
                        _finished.store(true);
                        break;
                    }
                }
            }

            if (_finished.load())
                break;

            std::this_thread::sleep_for(std::chrono::milliseconds(8));
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception in BoomerangProjectile::flightLoop: " << e.what() << std::endl;
        _finished.store(true);
    } catch (...) {
        std::cerr << "Unknown exception in BoomerangProjectile::flightLoop" << std::endl;
        _finished.store(true);
    }
}

void BoomerangProjectile::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || _finished.load())
        return;

    std::lock_guard<std::mutex> lock(_mutex);

    const int frame = std::clamp(_currentFrame, 0, std::max(0, _frameCount - 1));
    const sf::Texture& tex = (_frameCount > 0 && frame < _frameCount) ? _animFrames[frame] : _texture;

    sf::Sprite sprite(tex);

    const sf::Vector2u sz = tex.getSize();
    if (sz.x == 0 || sz.y == 0)
        return;

    sprite.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
    sprite.setPosition(_position);

    // Apply the continuous spin rotation
    sprite.setRotation(sf::degrees(_angleDeg));

    float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);
    float sc;
    if (_frameCount > 1) {
        // Animated boomerang sheet has large transparent margins.
        sc = (getDrawSize() * displayScale) / 31.0f;
    } else {
        sc = (getDrawSize() * displayScale) / static_cast<float>(sz.y);
        if (_singleFrameMode) {
            sc *= 0.4f;
        }
    }
    sprite.setScale({sc, sc});

    window.draw(sprite);
}
