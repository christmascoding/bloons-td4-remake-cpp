#include "TackShooter.hpp"
#include "Tack.hpp"
#include "BloonManager.hpp"
#include "ProjectileManager.hpp"
#include "Bloon.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <sstream>

static constexpr float PI = 3.14159265f;
static constexpr int NUM_TACKS = 8;  // 360° / 8 = 45° apart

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
//  Tack Shooter attack loop  (child thread)
//
//  When any bloon is within range, fire 8 tacks at once in all
//  compass directions, regardless of where the bloon actually is.
// ============================================================

void TackShooter::attackLoop() {
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();

    // Pre-load tack texture once
    Tack proto;
    proto.loadAssets();

    while (!_stopRequested.load() && _active.load()) {
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        if (dt > 0.1f)
            dt = 0.1f;

        dt *= GameConfig::instance().getSpeedMultiplier();

        sf::Vector2f pos;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            pos = _position;
        }

        // Check if any bloon is in range
        std::shared_ptr<Bloon> trigger;
        if (_bloonManager) {
            trigger = _bloonManager->getFirstBloonInRange(pos, getEffectiveRange());
        }

        if (trigger) {
            // Only accumulate attack timer while a bloon is in range
            float timer;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                _attackTimer += dt;
                timer = _attackTimer;
            }

            if (timer >= getAttackSpeed()) {
                {
                    std::lock_guard<std::mutex> lock(_mutex);
                    _attackTimer = 0.0f;  // reset, don't subtract (prevents burst)
                }

                // Fire 8 tacks in all directions
                if (_projectileManager) {
                    // clang-format off
                    printf("[%s] [TOWER_FIRE] tower=TackShooter projectile=Tack count=%d "
                           "from=(%.1f,%.1f) mode=radial\n",
                           debugTimestamp().c_str(), NUM_TACKS, pos.x, pos.y);
                    // clang-format on

                    for (int i = 0; i < NUM_TACKS; ++i) {
                        float angleDeg = i * (360.0f / NUM_TACKS);  // 0, 45, 90, ...

                        auto tack = std::make_unique<Tack>();
                        tack->loadAssets();
                        tack->setBloonManager(_bloonManager);
                        tack->launch(pos, nullptr, angleDeg);
                        _projectileManager->addProjectile(std::move(tack));
                    }
                }
            }
        } else {
            // Keep partial charge so transient target flicker doesn't starve firing,
            // while still capping stored charge to avoid large burst behaviour.
            std::lock_guard<std::mutex> lock(_mutex);
            if (_attackTimer > getAttackSpeed()) {
                _attackTimer = getAttackSpeed();
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
