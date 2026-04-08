#include "ProjectileManager.hpp"
#include <iostream>
#include <chrono>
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

ProjectileManager::~ProjectileManager() {
    clear();
}

void ProjectileManager::addProjectile(std::unique_ptr<Projectile> proj) {
    if (proj) {
        const sf::Vector2f p = proj->getPosition();
        // clang-format off
        printf("[%s] [PROJECTILE_SPAWN] type=%s pos=(%.1f,%.1f) angleDeg=%.1f damage=%d "
               "speed=%.1f maxTravel=%.1f\n",
               debugTimestamp().c_str(), proj->getTypeName().c_str(), p.x, p.y,
               proj->getAngle(), proj->getDamage(), proj->getSpeed(),
               proj->getMaxTravel());
        // clang-format on
    }

    std::lock_guard<std::mutex> lock(_mutex);
    _projectiles.push_back(std::move(proj));
}

void ProjectileManager::update() {
    std::vector<std::unique_ptr<Projectile>> finished;

    {
        std::lock_guard<std::mutex> lock(_mutex);

        for (auto it = _projectiles.begin(); it != _projectiles.end();) {
            if ((*it)->isFinished()) {
                finished.push_back(std::move(*it));
                it = _projectiles.erase(it);
            } else {
                ++it;
            }
        }
    }

    for (auto& proj : finished) {
        proj->join();
    }
}

void ProjectileManager::draw(sf::RenderWindow& window) const {
    std::lock_guard<std::mutex> lock(_mutex);
    for (const auto& proj : _projectiles) {
        proj->draw(window);
    }
}

void ProjectileManager::clear() {
    std::lock_guard<std::mutex> lock(_mutex);
    for (auto& proj : _projectiles) {
        proj->kill();
        proj->join();
    }
    _projectiles.clear();
}

void ProjectileManager::clearRoadSpikes() {
    std::vector<std::unique_ptr<Projectile>> spikes;

    {
        std::lock_guard<std::mutex> lock(_mutex);
        for (auto it = _projectiles.begin(); it != _projectiles.end();) {
            if ((*it)->getTypeName() == "RoadSpike") {
                spikes.push_back(std::move(*it));
                it = _projectiles.erase(it);
            } else {
                ++it;
            }
        }
    }

    for (auto& spike : spikes) {
        spike->kill();
        spike->join();
    }
}

int ProjectileManager::count() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return static_cast<int>(_projectiles.size());
}
