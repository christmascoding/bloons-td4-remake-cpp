#include "Bloon.hpp"
#include "GameConfig.hpp"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <chrono>

// ============================================================
//  Construction / destruction
// ============================================================

Bloon::Bloon() = default;

Bloon::~Bloon() {
    kill();
    join();
}

// ============================================================
//  Asset loading
// ============================================================

void Bloon::loadAssets() {
    std::string folder = getAssetFolder();
    int count = getFrameCount();
    _frames.resize(count);

    for (int i = 0; i < count; ++i) {
        std::string path = "assets/Bloons/" + folder + "/" + std::to_string(i + 1) + ".png";
        if (!_frames[i].loadFromFile(path)) {
            std::cerr << "Failed to load bloon frame: " << path << std::endl;
        }
    }
}

// ============================================================
//  Spawning / killing
// ============================================================

void Bloon::spawn(const std::vector<sf::Vector2f>& waypoints, float scaleFactor) {
    if (waypoints.empty())
        return;

    _waypoints = waypoints;
    _scaleFactor = scaleFactor;

    {
        std::lock_guard<std::mutex> lock(_mutex);
        _position = _waypoints.front();
        _hp = getMaxHp();
        _currentWpIndex = 1;
    }

    _alive.store(true);
    _finished.store(false);
    _stopRequested.store(false);
    _popStartNs.store(0);
    _popUntilNs.store(0);

    _thread = std::thread(&Bloon::movementLoop, this);
}

void Bloon::spawnAt(const std::vector<sf::Vector2f>& waypoints, float scaleFactor, sf::Vector2f startPos,
                    size_t startWpIndex) {
    if (waypoints.empty())
        return;

    _waypoints = waypoints;
    _scaleFactor = scaleFactor;

    {
        std::lock_guard<std::mutex> lock(_mutex);
        _position = startPos;
        _hp = getMaxHp();
        _currentWpIndex = startWpIndex;
    }

    _alive.store(true);
    _finished.store(false);
    _stopRequested.store(false);
    _popStartNs.store(0);
    _popUntilNs.store(0);

    _thread = std::thread(&Bloon::movementLoop, this);
}

void Bloon::kill() {
    _stopRequested.store(true);
    _alive.store(false);
}

void Bloon::join() {
    if (_thread.joinable()) {
        _thread.join();
    }
}

// ============================================================
//  Thread-safe accessors
// ============================================================

sf::Vector2f Bloon::getPosition() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _position;
}

int Bloon::getHp() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _hp;
}

size_t Bloon::getCurrentWaypointIndex() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _currentWpIndex;
}

void Bloon::freeze(float seconds) {
    using namespace std::chrono;
    auto expiryNs = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch() +
                                               duration_cast<nanoseconds>(duration<float>(seconds)))
                        .count();
    // Only extend, never shorten, an existing freeze
    long long current = _frozenUntilNs.load();
    if (expiryNs > current) {
        _frozenUntilNs.store(expiryNs);
    }
}

bool Bloon::isFrozen() const {
    using namespace std::chrono;
    long long nowNs = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
    return nowNs < _frozenUntilNs.load();
}

void Bloon::slow(float factor, float seconds) {
    if (!isSlowable())
        return;
    using namespace std::chrono;
    auto expiryNs = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch() +
                                               duration_cast<nanoseconds>(duration<float>(seconds)))
                        .count();
    // Only extend, never shorten, an existing slow
    long long current = _slowedUntilNs.load();
    if (expiryNs > current) {
        _slowedUntilNs.store(expiryNs);
    }
    // Apply the stronger (lower) factor if multiple sources overlap
    int newPpt = static_cast<int>(factor * 1000.0f);
    int curPpt = _slowFactorPpt.load();
    if (newPpt < curPpt) {
        _slowFactorPpt.store(newPpt);
    }
}

bool Bloon::isSlowed() const {
    using namespace std::chrono;
    long long nowNs = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
    return nowNs < _slowedUntilNs.load();
}

bool Bloon::isPopping() const {
    using namespace std::chrono;
    if (_alive.load())
        return false;
    long long untilNs = _popUntilNs.load();
    if (untilNs <= 0)
        return false;
    long long nowNs = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
    return nowNs < untilNs;
}

bool Bloon::isPopAnimationDone() const {
    using namespace std::chrono;
    if (_alive.load())
        return false;
    long long untilNs = _popUntilNs.load();
    if (untilNs <= 0)
        return true;
    long long nowNs = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
    return nowNs >= untilNs;
}

float Bloon::getSlowFactor() const {
    if (!isSlowed())
        return 1.0f;
    return _slowFactorPpt.load() / 1000.0f;
}

float Bloon::getSlowRemainingSeconds() const {
    using namespace std::chrono;
    long long nowNs  = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
    long long untilNs = _slowedUntilNs.load();
    if (untilNs <= nowNs)
        return 0.0f;
    return static_cast<float>(untilNs - nowNs) / 1'000'000'000.0f;
}

int Bloon::takeDamage(int amount, int layerPenetration) {
    std::lock_guard<std::mutex> lock(_mutex);

    if (amount <= 0) {
        return _hp;
    }

    _hp -= amount;

    if (_hp <= 0) {
        _hp = 0;
        _childRankReduction = layerPenetration;
        _alive.store(false);

        using namespace std::chrono;
        const long long nowNs = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
        const float popDurationSec = GameConfig::instance().getFloat("bloons.pop_animation_duration", 0.12f);
        const long long durationNs = std::max(0LL, static_cast<long long>(popDurationSec * 1'000'000'000.0f));
        _popStartNs.store(nowNs);
        _popUntilNs.store(nowNs + durationNs);
    }
    return _hp;
}

int Bloon::getChildRankReduction() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _childRankReduction;
}

// ============================================================
//  Rendering  (main thread)
// ============================================================

void Bloon::draw(sf::RenderWindow& window) {
    if (!_alive.load() && _finished.load() && isPopAnimationDone())
        return;

    std::lock_guard<std::mutex> lock(_mutex);

    if (_frames.empty())
        return;

    int frame = 0;
    const bool frozen = isFrozen();
    const bool slowed = isSlowed();
    const bool alive = _alive.load();

    // Frame mapping contract (6-frame packs):
    // 1=base, 2=glued, 3=frozen, 4=glued+frozen, 5/6=pop animation.
    if (!alive && _frames.size() >= 6) {
        using namespace std::chrono;
        const long long nowNs = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
        const long long startNs = _popStartNs.load();
        const long long untilNs = _popUntilNs.load();
        if (untilNs > startNs && nowNs < untilNs) {
            const long long halfNs = startNs + ((untilNs - startNs) / 2);
            frame = (nowNs < halfNs) ? 4 : 5;
        } else {
            frame = 5;
        }
    } else if (_frames.size() >= 4) {
        if (frozen && slowed) {
            frame = 3;
        } else if (frozen) {
            frame = 2;
        } else if (slowed) {
            frame = 1;
        } else {
            frame = 0;
        }
    } else {
        frame = 0;
    }

    frame = std::clamp(frame, 0, static_cast<int>(_frames.size()) - 1);

    sf::Sprite sprite(_frames[frame]);

    // Fallback tinting only when asset packs don't include dedicated state frames.
    if (_frames.size() < 4) {
        if (frozen) {
            sprite.setColor(sf::Color(150, 200, 255));
        } else if (slowed) {
            sprite.setColor(sf::Color(255, 230, 80));
        }
    }

    // Centre the sprite on the bloon position
    sf::Vector2u sz = _frames[frame].getSize();
    sprite.setOrigin({sz.x / 2.0f, sz.y / 2.0f});
    sprite.setPosition(_position);

    window.draw(sprite);
}

// ============================================================
//  Whirlwind / tornado utilities
// ============================================================

void Bloon::pushBack(float distance) {
    std::lock_guard<std::mutex> lock(_mutex);
    float remaining = distance;
    while (remaining > 0.0f && _currentWpIndex > 1) {
        sf::Vector2f prevWp = _waypoints[_currentWpIndex - 1];
        sf::Vector2f backDir = prevWp - _position;
        float distToPrev = std::sqrt(backDir.x * backDir.x + backDir.y * backDir.y);
        if (distToPrev < 0.01f) {
            _currentWpIndex--;
            continue;
        }
        if (remaining <= distToPrev) {
            _position += (backDir / distToPrev) * remaining;
            remaining = 0.0f;
        } else {
            _position = prevWp;
            _currentWpIndex--;
            remaining -= distToPrev;
        }
    }
}

void Bloon::clearSlow() {
    _slowedUntilNs.store(0);
    _slowFactorPpt.store(1000);
}

void Bloon::clearFreeze() {
    _frozenUntilNs.store(0);
}

// ============================================================
//  Movement thread
// ============================================================

void Bloon::movementLoop() {
    using clock = std::chrono::steady_clock;

    if (_waypoints.size() < 2) {
        _finished.store(true);
        _alive.store(false);
        return;
    }

    // Speed in window-pixels per second
    float speed = getSpeed() * _scaleFactor;

    size_t wpIndex;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        wpIndex = _currentWpIndex;
    }

    auto lastTime = clock::now();

    while (!_stopRequested.load() && _alive.load() && wpIndex < _waypoints.size()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;

        // Clamp large dt to avoid teleporting after a stall
        if (dt > 0.1f)
            dt = 0.1f;

        // Re-sync waypoint index — pushBack() may have changed _currentWpIndex
        {
            std::lock_guard<std::mutex> lock(_mutex);
            wpIndex = _currentWpIndex;
        }

        // Skip movement while frozen
        if (isFrozen()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(8));
            continue;
        }

        // Apply game-speed multiplier (fast-forward)
        dt *= GameConfig::instance().getSpeedMultiplier();

        sf::Vector2f target = _waypoints[wpIndex];
        sf::Vector2f pos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos = _position;
        }

        sf::Vector2f dir = target - pos;
        float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        if (dist < 1.0f) {
            // Reached this waypoint — advance to next
            {
                std::lock_guard<std::mutex> lock(_mutex);
                _position = target;
                _currentWpIndex = wpIndex + 1;
            }
            ++wpIndex;
        } else {
            // Move towards target — apply glue slow if active
            float effectiveSpeed = speed * getSlowFactor();
            sf::Vector2f step = (dir / dist) * effectiveSpeed * dt;
            float stepLen = std::sqrt(step.x * step.x + step.y * step.y);

            if (stepLen >= dist) {
                // Would overshoot — snap to target
                std::lock_guard<std::mutex> lock(_mutex);
                _position = target;
            } else {
                std::lock_guard<std::mutex> lock(_mutex);
                _position += step;
            }
        }

        // Sleep a tiny bit so we don't burn 100% CPU
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    // Reached the end (or was killed)
    _finished.store(true);
    _alive.store(false);
}
