#include <gtest/gtest.h>
#include "RedBloon.hpp"
#include "CeramicBloon.hpp"
#include "GameConfig.hpp"
#include <thread>
#include <chrono>
#include <cmath>

class BloonTest : public ::testing::Test {
protected:
    static void SetUpTestSuite() {
        GameConfig::instance().load("config.ini");
    }

    // Long straight path so bloon takes ages to finish
    std::vector<sf::Vector2f> longPath{
        {0.0f, 0.0f}, {1000000.0f, 0.0f}
    };

    // Three-segment path for pushBack tests
    std::vector<sf::Vector2f> triPath{
        {0.0f, 0.0f}, {500.0f, 0.0f}, {1000000.0f, 0.0f}
    };
};

// ============================================================
//  takeDamage
// ============================================================

TEST_F(BloonTest, TakeDamage_KillsBloon) {
    RedBloon bloon;
    bloon.spawn(longPath, 1.0f);
    // RedBloon HP = 1 from config
    EXPECT_EQ(bloon.getHp(), 1);
    EXPECT_TRUE(bloon.isAlive());

    int remaining = bloon.takeDamage(1);
    EXPECT_EQ(remaining, 0);
    EXPECT_FALSE(bloon.isAlive());

    bloon.kill();
    bloon.join();
}

TEST_F(BloonTest, TakeDamage_OverkillClampsToZero) {
    RedBloon bloon;
    bloon.spawn(longPath, 1.0f);

    int remaining = bloon.takeDamage(100); // way more than 1 HP
    EXPECT_EQ(remaining, 0);
    EXPECT_FALSE(bloon.isAlive());

    bloon.kill();
    bloon.join();
}

TEST_F(BloonTest, TakeDamage_ZeroAmountDoesNothing) {
    RedBloon bloon;
    bloon.spawn(longPath, 1.0f);

    int hpBefore = bloon.getHp();
    int returned = bloon.takeDamage(0);
    EXPECT_EQ(returned, hpBefore);
    EXPECT_TRUE(bloon.isAlive()); // still alive

    bloon.kill();
    bloon.join();
}

TEST_F(BloonTest, TakeDamage_NegativeAmountDoesNothing) {
    RedBloon bloon;
    bloon.spawn(longPath, 1.0f);

    int hpBefore = bloon.getHp();
    bloon.takeDamage(-5);
    EXPECT_EQ(bloon.getHp(), hpBefore);
    EXPECT_TRUE(bloon.isAlive());

    bloon.kill();
    bloon.join();
}

TEST_F(BloonTest, TakeDamage_LayerPenetrationIsStored) {
    RedBloon bloon;
    bloon.spawn(longPath, 1.0f);

    bloon.takeDamage(1, 2); // layer penetration = 2
    EXPECT_EQ(bloon.getChildRankReduction(), 2);

    bloon.kill();
    bloon.join();
}

TEST_F(BloonTest, TakeDamage_TriggersPoppingAnimation) {
    RedBloon bloon;
    bloon.spawn(longPath, 1.0f);

    bloon.takeDamage(1);
    EXPECT_FALSE(bloon.isAlive());
    // Pop animation should start immediately
    EXPECT_TRUE(bloon.isPopping());

    bloon.kill();
    bloon.join();
}

// ============================================================
//  freeze / isFrozen / clearFreeze
// ============================================================

TEST_F(BloonTest, Freeze_SetsFrozenState) {
    RedBloon bloon;
    EXPECT_FALSE(bloon.isFrozen());

    bloon.freeze(10.0f); // freeze for 10 seconds
    EXPECT_TRUE(bloon.isFrozen());
}

TEST_F(BloonTest, Freeze_ExtendsExistingFreeze) {
    RedBloon bloon;
    bloon.freeze(1.0f);
    EXPECT_TRUE(bloon.isFrozen());

    // Extending with a longer duration should keep it frozen
    bloon.freeze(100.0f);
    EXPECT_TRUE(bloon.isFrozen());
}

TEST_F(BloonTest, Freeze_DoesNotShortenExistingFreeze) {
    RedBloon bloon;
    bloon.freeze(100.0f); // long freeze
    // Trying to freeze for a shorter duration should not shorten it
    bloon.freeze(0.001f);
    // Still should be frozen (100s hasn't expired)
    EXPECT_TRUE(bloon.isFrozen());
}

TEST_F(BloonTest, ClearFreeze_RemovesFrozenState) {
    RedBloon bloon;
    bloon.freeze(100.0f);
    EXPECT_TRUE(bloon.isFrozen());

    bloon.clearFreeze();
    EXPECT_FALSE(bloon.isFrozen());
}

// ============================================================
//  slow / isSlowed / clearSlow / getSlowFactor
// ============================================================

TEST_F(BloonTest, Slow_SetsSlowedState) {
    RedBloon bloon;
    EXPECT_FALSE(bloon.isSlowed());

    bloon.slow(0.5f, 10.0f);
    EXPECT_TRUE(bloon.isSlowed());
}

TEST_F(BloonTest, Slow_CorrectSlowFactor) {
    RedBloon bloon;
    bloon.slow(0.5f, 10.0f);
    EXPECT_NEAR(bloon.getSlowFactor(), 0.5f, 0.001f);
}

TEST_F(BloonTest, Slow_StrongerFactorWins) {
    RedBloon bloon;
    bloon.slow(0.7f, 10.0f); // 70% speed
    bloon.slow(0.3f, 10.0f); // 30% speed (stronger slow)

    // Should pick the lower (stronger) factor
    EXPECT_NEAR(bloon.getSlowFactor(), 0.3f, 0.001f);
}

TEST_F(BloonTest, Slow_WeakerFactorDoesNotOverride) {
    RedBloon bloon;
    bloon.slow(0.3f, 10.0f); // 30% speed (strong)
    bloon.slow(0.8f, 10.0f); // 80% speed (weaker)

    // Should stay at 0.3 (stronger slow persists)
    EXPECT_NEAR(bloon.getSlowFactor(), 0.3f, 0.001f);
}

TEST_F(BloonTest, Slow_NotSlowedFactorIsOne) {
    RedBloon bloon;
    // Not slowed → factor should be 1.0
    EXPECT_FLOAT_EQ(bloon.getSlowFactor(), 1.0f);
}

TEST_F(BloonTest, ClearSlow_RemovesSlowedState) {
    RedBloon bloon;
    bloon.slow(0.5f, 10.0f);
    EXPECT_TRUE(bloon.isSlowed());

    bloon.clearSlow();
    EXPECT_FALSE(bloon.isSlowed());
    EXPECT_FLOAT_EQ(bloon.getSlowFactor(), 1.0f);
}

// ============================================================
//  Ceramic: not slowable
// ============================================================

TEST_F(BloonTest, CeramicIsNotSlowable) {
    CeramicBloon ceramic;
    EXPECT_FALSE(ceramic.isSlowable());

    ceramic.slow(0.5f, 10.0f);
    // slow() should have no effect on non-slowable bloon
    EXPECT_FALSE(ceramic.isSlowed());
    EXPECT_FLOAT_EQ(ceramic.getSlowFactor(), 1.0f);
}

// ============================================================
//  pushBack
// ============================================================

TEST_F(BloonTest, PushBack_MovesBloonBackward) {
    // Spawn at (700, 0) heading toward triPath[2]=(1000000, 0)
    // prevWp = triPath[1] = (500, 0)
    RedBloon bloon;
    bloon.spawnAt(triPath, 1.0f, {700.0f, 0.0f}, 2);

    // Freeze immediately to stop movement, then wait for thread to see the freeze
    bloon.freeze(60.0f);
    std::this_thread::sleep_for(std::chrono::milliseconds(30));

    sf::Vector2f posBefore = bloon.getPosition();
    bloon.pushBack(100.0f);
    sf::Vector2f posAfter = bloon.getPosition();

    // Should have moved backward (decreasing x)
    EXPECT_LT(posAfter.x, posBefore.x);
    // Should have moved approximately 100 pixels
    EXPECT_NEAR(posBefore.x - posAfter.x, 100.0f, 5.0f);

    bloon.kill();
    bloon.join();
}

TEST_F(BloonTest, PushBack_StopsAtWaypointBoundary) {
    // Bloon at wp index 2, very close to prevWp[1]
    // pushBack(1000) should not go past waypoint 0
    RedBloon bloon;
    std::vector<sf::Vector2f> path = {
        {0.0f, 0.0f}, {10.0f, 0.0f}, {200.0f, 0.0f}
    };
    bloon.spawnAt(path, 1.0f, {100.0f, 0.0f}, 2);
    bloon.freeze(60.0f);
    std::this_thread::sleep_for(std::chrono::milliseconds(30));

    // Push back by a large amount — should clamp at index 1 (can't go past wp 1)
    bloon.pushBack(10000.0f);
    sf::Vector2f posAfter = bloon.getPosition();

    // Should not go past x=0 (the first waypoint)
    EXPECT_GE(posAfter.x, 0.0f);

    bloon.kill();
    bloon.join();
}
