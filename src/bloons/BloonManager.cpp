#include "BloonManager.hpp"
#include "GameConfig.hpp"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <climits>
#include <limits>

namespace {
/**
 * Track-progress score for a bloon.  Higher = further along the path.
 *
 * Formula: wpIndex * 1e6 - distanceToNextWaypoint
 *   - Primary sort: waypoint index (larger = further)
 *   - Tie-break:    distance remaining to the NEXT waypoint
 *                   (smaller = bloon has already covered more of the segment)
 */
float trackProgress(const Bloon* b, const std::vector<sf::Vector2f>& waypoints) {
    if (!b)
        return -1.0f;
    const size_t wpIdx = b->getCurrentWaypointIndex();
    const float primary = static_cast<float>(wpIdx) * 1'000'000.0f;
    if (wpIdx < waypoints.size()) {
        const sf::Vector2f pos = b->getPosition();
        const sf::Vector2f next = waypoints[wpIdx];
        const float dx = next.x - pos.x;
        const float dy = next.y - pos.y;
        return primary - std::sqrt(dx * dx + dy * dy);
    }
    return primary;
}
}  // namespace

BloonManager::~BloonManager() {
    clear();
}

// ============================================================
//  Assets
// ============================================================

void BloonManager::loadAssets() {
    // Pre-load one prototype of each type so textures are cached.
    // Individual bloons will load from disk (fast after first time).
    for (int rank = 0; rank <= MAX_RANK; ++rank) {
        auto proto = createByRank(rank);
        if (proto)
            proto->loadAssets();
    }
}

// ============================================================
//  Path
// ============================================================

void BloonManager::setPath(const std::vector<sf::Vector2f>& waypoints, float scaleFactor) {
    _waypoints = waypoints;
    _scaleFactor = scaleFactor;
}

// ============================================================
//  Factory
// ============================================================

std::shared_ptr<Bloon> BloonManager::createByRank(int rank) {
    switch (rank) {
        case 0:
            return std::make_shared<RedBloon>();
        case 1:
            return std::make_shared<BlueBloon>();
        case 2:
            return std::make_shared<GreenBloon>();
        case 3:
            return std::make_shared<YellowBloon>();
        case 4:
            return std::make_shared<PinkBloon>();
        case 5:
            return std::make_shared<BlackBloon>();
        case 6:
            return std::make_shared<WhiteBloon>();
        case 7:
            return std::make_shared<ZebraBloon>();
        case 8:
            return std::make_shared<RainbowBloon>();
        case 9:
            return std::make_shared<CeramicBloon>();
        case 10:
            return std::make_shared<MoabBloon>();
        default:
            std::cerr << "BloonManager: unknown rank " << rank << std::endl;
            return nullptr;
    }
}

// ============================================================
//  Effective HP  (recursive, includes child cascade)
//
//  ehp(0) = hp(0)                          (Red has no children)
//  ehp(n) = hp(n) + 2 * ehp(n-1)          (each pop spawns 2 children)
//
//  Values with default config:
//   Red=1  Blue=4  Green=11  Yellow=26  Pink=57  Black=120
//   White=246  Zebra=500  Rainbow=1010  Ceramic=2035  MOAB=4270
// ============================================================

int BloonManager::effectiveHpForRank(int rank) {
    if (rank <= 0) {
        auto b = createByRank(0);
        return b ? b->getMaxHp() : 1;
    }
    auto b = createByRank(rank);
    int hp = b ? b->getMaxHp() : 1;
    return hp + 2 * effectiveHpForRank(rank - 1);
}

// ============================================================
//  Wave generation  (HP-budget based)
// ============================================================

std::vector<int> BloonManager::generateWaveComposition(int round) {
    auto& cfg = GameConfig::instance();
    float linear = cfg.getFloat("wave.hp_linear", 5.0f);
    float quadratic = cfg.getFloat("wave.hp_quadratic", 3.0f);
    int budget = static_cast<int>(linear * round + quadratic * round * round);

    int unlockInterval = cfg.getInt("wave.rank_unlock_interval", 5);
    int maxRank = std::min(MAX_RANK, round / unlockInterval);
    int minCount = 5 + round / 2;

    std::vector<int> composition;
    int remaining = budget;

    // Fill from highest available rank downward.
    // Each rank gets ~2/3 of what it could maximally fill, to leave room
    // for variety at lower ranks.
    for (int rank = maxRank; rank >= 0 && remaining > 0; --rank) {
        int ehp = effectiveHpForRank(rank);
        if (ehp > remaining && rank > 0)
            continue;

        int count = remaining / ehp;
        if (count < 1)
            continue;

        // Reserve some budget for lower ranks (except rank 0 which gets the rest)
        if (rank > 0) {
            count = std::max(1, count * 2 / 3);
        }

        for (int i = 0; i < count && remaining >= ehp; ++i) {
            composition.push_back(rank);
            remaining -= ehp;
        }
    }

    // Ensure a minimum bloon count by padding with reds
    while (static_cast<int>(composition.size()) < minCount) {
        composition.push_back(0);
    }

    // Sort ascending so weaker bloons arrive first (BTD-style escalation)
    std::sort(composition.begin(), composition.end());

    return composition;
}

void BloonManager::startWaveForRound(int round) {
    auto& cfg = GameConfig::instance();
    float baseInterval = cfg.getFloat("wave.spawn_interval_base", 0.6f);
    float intervalDecay = cfg.getFloat("wave.spawn_interval_decay", 0.01f);
    float minInterval = cfg.getFloat("wave.spawn_interval_min", 0.15f);

    _waveInterval = std::max(minInterval, baseInterval - intervalDecay * round);
    _waveTimer = 0.0f;  // spawn first one immediately

    _waveQueue = generateWaveComposition(round);

    std::cout << "Wave " << round << ": " << _waveQueue.size() << " bloons, interval " << _waveInterval
              << "s, budget effective HP ~" << (5 * round + 3 * round * round) << std::endl;
}

// ============================================================
//  Update  (logic thread)
// ============================================================

void BloonManager::update(float dt) {
    // Apply game-speed multiplier (fast-forward)
    dt *= GameConfig::instance().getSpeedMultiplier();

    // --- wave spawning from queue ---
    if (!_waveQueue.empty()) {
        _waveTimer -= dt;
        if (_waveTimer <= 0.0f) {
            int rank = _waveQueue.front();
            _waveQueue.erase(_waveQueue.begin());

            auto bloon = createByRank(rank);
            if (bloon) {
                bloon->loadAssets();
                bloon->spawn(_waypoints, _scaleFactor);

                std::lock_guard<std::mutex> lock(_bloonsMutex);
                _bloons.push_back(std::move(bloon));
            }

            _waveTimer += _waveInterval;
        }
    }

    // --- reap finished/dead bloons (may spawn children) ---
    reapFinished();
}

void BloonManager::reapFinished() {
    // Collect children to add after the iteration
    std::vector<std::shared_ptr<Bloon>> toJoin;
    std::vector<std::shared_ptr<Bloon>> children;

    {
        std::lock_guard<std::mutex> lock(_bloonsMutex);

        for (auto it = _bloons.begin(); it != _bloons.end();) {
            Bloon* b = it->get();
            const int hp = b->getHp();

            if (!b->isAlive() && hp <= 0) {
                // Killed (HP <= 0): keep rendering until pop animation finishes.
                if (!b->isPopAnimationDone()) {
                    ++it;
                    continue;
                }

                // Pop is complete — award gold and spawn children.
                _pendingReward += b->getReward();

                int rank = b->getRank();
                if (rank > 0) {
                    sf::Vector2f pos = b->getPosition();
                    size_t wpIdx = b->getCurrentWaypointIndex();

                    const bool  parentSlowed      = b->isSlowed();
                    const float parentSlowFactor  = b->getSlowFactor();
                    const float parentSlowRemain  = b->getSlowRemainingSeconds();

                    // Layer penetration: skip ranks so powerful projectiles collapse
                    // bloon layers without spawning every intermediate child.
                    const int reduction = b->getChildRankReduction();
                    const int childRank = std::max(0, rank - 1 - reduction);

                    for (int i = 0; i < 2; ++i) {
                        auto child = createByRank(childRank);
                        if (child) {
                            child->loadAssets();
                            child->spawnAt(_waypoints, _scaleFactor, pos, wpIdx);
                            // Inherit glue slow so children remain sticky after pop
                            if (parentSlowed && parentSlowRemain > 0.0f)
                                child->slow(parentSlowFactor, parentSlowRemain);
                            children.push_back(std::move(child));
                        }
                    }
                }

                toJoin.push_back(*it);
                it = _bloons.erase(it);
            } else if (b->isFinished()) {
                // Reached the end of the path
                if (hp > 0) {
                    ++_leakedCount;
                }
                toJoin.push_back(*it);
                it = _bloons.erase(it);
            } else {
                ++it;
            }
        }

        // Add spawned children to the active list
        for (auto& child : children) {
            _bloons.push_back(std::move(child));
        }
    }

    // Join dead/finished bloon threads after releasing _bloonsMutex so targeting queries don't stall.
    for (auto& b : toJoin) {
        b->join();
    }
}

// ============================================================
//  Draw  (render thread)
// ============================================================

void BloonManager::draw(sf::RenderWindow& window) {
    std::lock_guard<std::mutex> lock(_bloonsMutex);
    for (auto& bloon : _bloons) {
        bloon->draw(window);
    }
}

// ============================================================
//  Misc
// ============================================================

void BloonManager::clear() {
    _waveQueue.clear();

    std::lock_guard<std::mutex> lock(_bloonsMutex);
    for (auto& b : _bloons) {
        b->kill();
        b->join();
    }
    _bloons.clear();
}

int BloonManager::activeCount() const {
    std::lock_guard<std::mutex> lock(_bloonsMutex);
    return static_cast<int>(_bloons.size()) + static_cast<int>(_waveQueue.size());
}

int BloonManager::popReward() {
    int r = _pendingReward;
    _pendingReward = 0;
    return r;
}

std::shared_ptr<Bloon> BloonManager::getFirstBloonInRange(sf::Vector2f pos, float range) const {
    std::lock_guard<std::mutex> lock(_bloonsMutex);
    std::shared_ptr<Bloon> best;
    float bestProgress = -1.0f;
    for (const auto& bloon : _bloons) {
        Bloon* b = bloon.get();
        if (!b->isAlive())
            continue;
        const sf::Vector2f bp = b->getPosition();
        const float dx = bp.x - pos.x;
        const float dy = bp.y - pos.y;
        if (std::sqrt(dx * dx + dy * dy) > range)
            continue;
        const float p = trackProgress(b, _waypoints);
        if (p > bestProgress) {
            bestProgress = p;
            best = bloon;
        }
    }
    return best;
}

std::shared_ptr<Bloon> BloonManager::getLastBloonInRange(sf::Vector2f pos, float range) const {
    std::lock_guard<std::mutex> lock(_bloonsMutex);
    std::shared_ptr<Bloon> best;
    float bestProgress = std::numeric_limits<float>::max();
    for (const auto& bloon : _bloons) {
        Bloon* b = bloon.get();
        if (!b->isAlive())
            continue;
        const sf::Vector2f bp = b->getPosition();
        const float dx = bp.x - pos.x;
        const float dy = bp.y - pos.y;
        if (std::sqrt(dx * dx + dy * dy) > range)
            continue;
        const float p = trackProgress(b, _waypoints);
        if (p < bestProgress) {
            bestProgress = p;
            best = bloon;
        }
    }
    return best;
}

std::shared_ptr<Bloon> BloonManager::getStrongestBloonInRange(sf::Vector2f pos, float range) const {
    std::lock_guard<std::mutex> lock(_bloonsMutex);
    std::shared_ptr<Bloon> best;
    int bestHp = -1;
    for (const auto& bloon : _bloons) {
        Bloon* b = bloon.get();
        if (!b->isAlive())
            continue;
        sf::Vector2f bp = b->getPosition();
        float dx = bp.x - pos.x;
        float dy = bp.y - pos.y;
        if (std::sqrt(dx * dx + dy * dy) > range)
            continue;
        int hp = b->getHp();
        if (hp > bestHp) {
            bestHp = hp;
            best = bloon;
        }
    }
    return best;
}

std::shared_ptr<Bloon> BloonManager::getWeakestBloonInRange(sf::Vector2f pos, float range) const {
    std::lock_guard<std::mutex> lock(_bloonsMutex);
    std::shared_ptr<Bloon> best;
    int bestHp = INT_MAX;
    for (const auto& bloon : _bloons) {
        Bloon* b = bloon.get();
        if (!b->isAlive())
            continue;
        sf::Vector2f bp = b->getPosition();
        float dx = bp.x - pos.x;
        float dy = bp.y - pos.y;
        if (std::sqrt(dx * dx + dy * dy) > range)
            continue;
        int hp = b->getHp();
        if (hp < bestHp) {
            bestHp = hp;
            best = bloon;
        }
    }
    return best;
}

std::vector<std::shared_ptr<Bloon>> BloonManager::getBloonsInRange(sf::Vector2f pos, float range) const {
    std::vector<std::shared_ptr<Bloon>> hits;
    std::lock_guard<std::mutex> lock(_bloonsMutex);

    for (const auto& bloon : _bloons) {
        Bloon* b = bloon.get();
        if (!b->isAlive())
            continue;

        sf::Vector2f bp = b->getPosition();
        float dx = bp.x - pos.x;
        float dy = bp.y - pos.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist <= range) {
            hits.push_back(bloon);
        }
    }

    return hits;
}

void BloonManager::freezeAllInRadius(sf::Vector2f pos, float radius, float duration) const {
    std::lock_guard<std::mutex> lock(_bloonsMutex);
    for (auto& b : _bloons) {
        if (!b->isAlive())
            continue;
        sf::Vector2f bp = b->getPosition();
        float dx = bp.x - pos.x;
        float dy = bp.y - pos.y;
        if (std::sqrt(dx * dx + dy * dy) <= radius) {
            b->freeze(duration);
        }
    }
}

void BloonManager::slowAllInRadius(sf::Vector2f pos, float radius, float factor, float duration,
                                   bool forceSlowable) const {
    std::lock_guard<std::mutex> lock(_bloonsMutex);
    for (auto& b : _bloons) {
        if (!b->isAlive()) continue;
        if (!forceSlowable && !b->isSlowable()) continue;
        sf::Vector2f bp = b->getPosition();
        float dx = bp.x - pos.x;
        float dy = bp.y - pos.y;
        if (std::sqrt(dx * dx + dy * dy) <= radius) {
            b->slow(factor, duration);
        }
    }
}

void BloonManager::damageAllInRadius(sf::Vector2f pos, float radius, int damage, int layerPenetration) const {
    std::lock_guard<std::mutex> lock(_bloonsMutex);
    for (auto& b : _bloons) {
        if (!b->isAlive())
            continue;
        sf::Vector2f bp = b->getPosition();
        float dx = bp.x - pos.x;
        float dy = bp.y - pos.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist <= radius) {
            b->takeDamage(damage, layerPenetration);
        }
    }
}
