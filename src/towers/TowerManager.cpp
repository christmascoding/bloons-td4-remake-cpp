#include "TowerManager.hpp"
#include <iostream>
#include <cmath>

// ============================================================
//  Destruction
// ============================================================

TowerManager::~TowerManager() {
    clear();
}

// ============================================================
//  Factory
// ============================================================

std::unique_ptr<Tower> TowerManager::createTower(int catalogueIndex) {
    // Tower catalogue indices match the order in GameHUD.cpp TOWER_CATALOGUE
    std::unique_ptr<Tower> t;
    switch (catalogueIndex) {
        case 0:
            t = std::make_unique<DartMonkey>();
            break;
        case 1:
            t = std::make_unique<TackShooter>();
            break;
        case 2:
            t = std::make_unique<BoomerangMonkey>();
            break;
        case 3:
            t = std::make_unique<BombTower>();
            break;
        case 4:
            t = std::make_unique<IceTower>();
            break;
        case 5:
            t = std::make_unique<GlueGunner>();
            break;
        case 6:
            t = std::make_unique<SuperMonkey>();
            break;
        case 7:
            t = std::make_unique<MonkeyBeacon>();
            break;
        case 8:
            t = std::make_unique<MortarTower>();
            break;
        case 9:
            t = std::make_unique<MonkeyAce>();
            break;
        case 10:
            t = std::make_unique<MonkeyApprentice>();
            break;
        case 11:
            t = std::make_unique<BananaFarm>();
            break;
        case 12:
            t = std::make_unique<SpikeFactory>();
            break;
        case 13:
            t = std::make_unique<DartlingGun>();
            break;
        case 14:
            t = std::make_unique<MonkeyBuccaneer>();
            break;
        default:
            std::cerr << "TowerManager: tower index " << catalogueIndex << " not yet implemented" << std::endl;
            return nullptr;
    }
    if (t)
        t->setCatalogueIndex(catalogueIndex);
    return t;
}

// ============================================================
//  Placement
// ============================================================

bool TowerManager::placeTower(std::unique_ptr<Tower> tower, sf::Vector2f pos, const Map& map, bool skipValidation) {
    if (!tower)
        return false;

    if (!skipValidation) {
        // Terrain checks
        if (tower->requiresLand() && !map.isLand(pos.x, pos.y)) {
            std::cout << "Cannot place tower: not on land" << std::endl;
            return false;
        }
        if (tower->requiresWater() && !map.isWater(pos.x, pos.y)) {
            std::cout << "Cannot place tower: not on water" << std::endl;
            return false;
        }

        // Check spacing with existing towers
        if (!hasSpaceAt(pos, MIN_TOWER_SPACING)) {
            std::cout << "Cannot place tower: too close to another tower" << std::endl;
            return false;
        }
    }

    std::cerr << "[TowerManager] placeTower: calling loadAssets, _towers.size()=" << _towers.size() << "\n" << std::flush;
    tower->loadAssets();
    std::cerr << "[TowerManager] placeTower: loadAssets done, calling setBloonManager\n" << std::flush;
    tower->setBloonManager(_bloonManager);
    tower->setProjectileManager(_projectileManager);

    // If this is a path-aware tower (e.g. Spike Factory), pass the waypoints
    if (auto* sf = dynamic_cast<SpikeFactory*>(tower.get())) {
        sf->setPathWaypoints(_pathWaypoints);
    }

    std::cerr << "[TowerManager] placeTower: calling place()\n" << std::flush;
    tower->place(pos);
    std::cerr << "[TowerManager] placeTower: place() done, pushing to _towers\n" << std::flush;

    {
        std::lock_guard<std::mutex> lock(_mutex);
        tower->setRoundActive(_roundActive);  // inherit current round state
        _towers.push_back(std::move(tower));
    }
    std::cerr << "[TowerManager] placeTower: push_back done, _towers.size()=" << _towers.size() << "\n" << std::flush;

    std::cout << "Tower placed at (" << pos.x << ", " << pos.y << ")" << std::endl;
    return true;
}

// ============================================================
//  Drawing
// ============================================================

void TowerManager::draw(sf::RenderWindow& window) const {
    std::lock_guard<std::mutex> lock(_mutex);
    for (const auto& tower : _towers) {
        tower->draw(window);
    }
}

void TowerManager::drawMortarTargets(sf::RenderWindow& window) const {
    std::lock_guard<std::mutex> lock(_mutex);
    for (const auto& tower : _towers) {
        auto* mortar = dynamic_cast<MortarTower*>(tower.get());
        if (!mortar || !mortar->hasTarget())
            continue;

        sf::Vector2f tp = mortar->getTargetPos();
        const float r = 10.0f;

        // Crosshair lines
        sf::RectangleShape h({r * 2.0f, 2.0f});
        h.setOrigin({r, 1.0f});
        h.setPosition(tp);
        h.setFillColor(sf::Color(255, 80, 0, 200));
        window.draw(h);

        sf::RectangleShape v({2.0f, r * 2.0f});
        v.setOrigin({1.0f, r});
        v.setPosition(tp);
        v.setFillColor(sf::Color(255, 80, 0, 200));
        window.draw(v);

        // Circle outline
        sf::CircleShape circle(r);
        circle.setOrigin({r, r});
        circle.setPosition(tp);
        circle.setFillColor(sf::Color::Transparent);
        circle.setOutlineColor(sf::Color(255, 80, 0, 200));
        circle.setOutlineThickness(1.5f);
        window.draw(circle);
    }
}

// ============================================================
//  Iteration  (for save/load)
// ============================================================

void TowerManager::forEachTower(const std::function<void(const Tower&)>& fn) const {
    std::lock_guard<std::mutex> lock(_mutex);
    for (const auto& t : _towers) {
        if (t)
            fn(*t);
    }
}

// ============================================================
//  Cleanup
// ============================================================

void TowerManager::clear() {
    std::lock_guard<std::mutex> lock(_mutex);
    for (auto& tower : _towers) {
        tower->kill();
    }
    for (auto& tower : _towers) {
        tower->join();
    }
    _towers.clear();
}

int TowerManager::count() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return static_cast<int>(_towers.size());
}

void TowerManager::setRoundActive(bool active) {
    std::lock_guard<std::mutex> lock(_mutex);
    _roundActive = active;
    for (auto& tower : _towers) {
        tower->setRoundActive(active);
    }
}

void TowerManager::feedMousePosition(sf::Vector2f pos) {
    std::lock_guard<std::mutex> lock(_mutex);
    for (auto& tower : _towers) {
        tower->setMouseTarget(pos);
    }
}

Tower* TowerManager::getTowerAt(sf::Vector2f pos, float radius) const {
    std::lock_guard<std::mutex> lock(_mutex);
    for (const auto& tower : _towers) {
        sf::Vector2f tp = tower->getPosition();
        float dx = pos.x - tp.x;
        float dy = pos.y - tp.y;
        if (std::sqrt(dx * dx + dy * dy) <= radius)
            return tower.get();
    }
    return nullptr;
}

int TowerManager::removeTower(Tower* ptr) {
    std::unique_ptr<Tower> toRemove;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        for (auto it = _towers.begin(); it != _towers.end(); ++it) {
            if (it->get() == ptr) {
                toRemove = std::move(*it);
                _towers.erase(it);
                break;
            }
        }
    }
    if (!toRemove)
        return 0;
    int sellValue = toRemove->getSellValue();
    toRemove->kill();
    toRemove->join();
    return sellValue;
}

bool TowerManager::hasSpaceAt(sf::Vector2f pos, float minDist) const {
    if (minDist < 0.0f) {
        minDist = GameConfig::instance().getFloat("game.min_tower_spacing", 30.0f);
    }
    std::lock_guard<std::mutex> lock(_mutex);
    for (const auto& tower : _towers) {
        sf::Vector2f tp = tower->getPosition();
        float dx = pos.x - tp.x;
        float dy = pos.y - tp.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist < minDist)
            return false;
    }
    return true;
}

void TowerManager::applyBeaconEffects() {
    std::lock_guard<std::mutex> lock(_mutex);

    // Collect all placed beacons (position + influence radius)
    struct BeaconInfo {
        sf::Vector2f pos;
        float range;
        float mult;
    };
    std::vector<BeaconInfo> beacons;
    for (const auto& tower : _towers) {
        if (auto* b = dynamic_cast<MonkeyBeacon*>(tower.get())) {
            beacons.push_back({b->getPosition(), b->getRange(), b->getRangeMultiplierBonus()});
        }
    }

    // For every non-beacon tower, apply the strongest beacon multiplier in range
    for (const auto& tower : _towers) {
        if (dynamic_cast<MonkeyBeacon*>(tower.get()))
            continue;

        sf::Vector2f pos = tower->getPosition();
        float best = 1.0f;
        for (const auto& b : beacons) {
            float dx = pos.x - b.pos.x;
            float dy = pos.y - b.pos.y;
            if (std::sqrt(dx * dx + dy * dy) <= b.range) {
                if (b.mult > best)
                    best = b.mult;
            }
        }
        tower->setRangeMultiplier(best);
    }
}

int TowerManager::collectBananaIncome() const {
    std::lock_guard<std::mutex> lock(_mutex);
    int total = 0;
    for (const auto& tower : _towers) {
        if (auto* farm = dynamic_cast<BananaFarm*>(tower.get())) {
            total += farm->getIncomePerRound();
        }
    }
    return total;
}
