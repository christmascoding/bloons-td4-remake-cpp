#include "SpikeFactory.hpp"
#include "RoadSpike.hpp"
#include "BloonManager.hpp"
#include "ProjectileManager.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <random>
#include <iostream>
#include <iomanip>
#include <sstream>

namespace {
std::string debugTimestamp() {
    using namespace std::chrono;
    const auto now = system_clock::now();
    const auto t = system_clock::to_time_t(now);
    const auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%H:%M:%S") << "." << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}
}  // namespace

// ============================================================
//  Path-point sampling within range
// ============================================================

std::vector<sf::Vector2f> SpikeFactory::getPathPointsInRange() const {
    std::vector<sf::Vector2f> result;
    if (_pathWaypoints.size() < 2)
        return result;

    sf::Vector2f pos = getPosition();
    float range = getEffectiveRange();
    float rangeSq = range * range;

    // Walk along every segment of the path and sample points every ~10 px.
    // Keep only those within range.
    const float sampleStep = 10.0f;

    for (size_t i = 0; i + 1 < _pathWaypoints.size(); ++i) {
        sf::Vector2f a = _pathWaypoints[i];
        sf::Vector2f b = _pathWaypoints[i + 1];

        sf::Vector2f seg = b - a;
        float segLen = std::sqrt(seg.x * seg.x + seg.y * seg.y);
        if (segLen < 1.0f)
            continue;

        int steps = static_cast<int>(segLen / sampleStep);
        if (steps < 1)
            steps = 1;

        for (int s = 0; s <= steps; ++s) {
            float t = static_cast<float>(s) / static_cast<float>(steps);
            sf::Vector2f pt = a + seg * t;

            float dx = pt.x - pos.x;
            float dy = pt.y - pos.y;
            if (dx * dx + dy * dy <= rangeSq) {
                result.push_back(pt);
            }
        }
    }

    return result;
}

// ============================================================
//  Attack loop  (child thread)
// ============================================================

void SpikeFactory::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    // Spike Factory doesn't rotate — set to cancel the +90 offset in Tower::draw()
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _rotationDeg = -90.0f;
    }

    std::mt19937 rng(std::random_device{}());

    // Pre-compute path positions in range (tower doesn't move)
    std::vector<sf::Vector2f> validPositions = getPathPointsInRange();

    if (validPositions.empty()) {
        std::cout << "SpikeFactory: no path points in range — tower will be idle" << std::endl;
    }

    while (!_stopRequested.load() && _active.load()) {
        // Only produce spikes while a round is active
        if (!_roundActive.load()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            lastTime = clock::now();  // reset so we don't accumulate dt
            continue;
        }

        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.1f)
            dt = 0.1f;

        // Apply game-speed multiplier (fast-forward)
        dt *= GameConfig::instance().getSpeedMultiplier();

        // Accumulate timer and check if ready to spawn (atomic operation)
        bool shouldSpawn = false;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _attackTimer += dt;
            if (_attackTimer >= getAttackSpeed() && !validPositions.empty()) {
                _attackTimer -= getAttackSpeed();
                shouldSpawn = true;
            }
        }

        if (shouldSpawn) {
            // Pick a random path position within range
            std::uniform_int_distribution<size_t> dist(0, validPositions.size() - 1);
            sf::Vector2f spikePos = validPositions[dist(rng)];

            // Spawn a road spike at that position
            if (_projectileManager) {
                sf::Vector2f factoryPos;
                {
                    std::lock_guard<std::mutex> lock(_mutex);
                    factoryPos = _position;
                }
                auto spike = std::make_unique<RoadSpike>();
                spike->loadAssets();
                spike->setBloonManager(_bloonManager);
                spike->placeAt(spikePos, factoryPos);
                // clang-format off
                printf("[%s] [TOWER_FIRE] tower=SpikeFactory projectile=RoadSpike count=1 "
                       "spawnAt=(%.1f,%.1f)\n",
                       debugTimestamp().c_str(), spikePos.x, spikePos.y);
                // clang-format on
                _projectileManager->addProjectile(std::move(spike));
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
