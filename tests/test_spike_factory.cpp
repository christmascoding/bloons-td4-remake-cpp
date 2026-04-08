#include <gtest/gtest.h>
#include "SpikeFactory.hpp"
#include "GameConfig.hpp"
#include <cmath>

class SpikeFactoryTest : public ::testing::Test {
protected:
    static void SetUpTestSuite() {
        GameConfig::instance().load("config.ini");
    }

    // Default range from config: 120.0
    static constexpr float RANGE = 120.0f;

    // Factory positioned at origin (default _position = {0,0})
    SpikeFactory factory_;
};

static float dist(sf::Vector2f a, sf::Vector2f b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

// ============================================================
//  Empty / degenerate waypoints
// ============================================================

TEST_F(SpikeFactoryTest, EmptyWaypoints_ReturnsEmpty) {
    // No waypoints set → result must be empty
    auto pts = factory_.getPathPointsInRange();
    EXPECT_TRUE(pts.empty());
}

TEST_F(SpikeFactoryTest, SingleWaypoint_ReturnsEmpty) {
    factory_.setPathWaypoints({{50.0f, 0.0f}});
    auto pts = factory_.getPathPointsInRange();
    EXPECT_TRUE(pts.empty());
}

// ============================================================
//  Path through range
// ============================================================

TEST_F(SpikeFactoryTest, PathThroughOrigin_HasPoints) {
    // Segment from (-200, 0) to (200, 0) passes through origin
    factory_.setPathWaypoints({{-200.0f, 0.0f}, {200.0f, 0.0f}});
    auto pts = factory_.getPathPointsInRange();
    EXPECT_FALSE(pts.empty());
}

TEST_F(SpikeFactoryTest, AllReturnedPoints_AreWithinRange) {
    factory_.setPathWaypoints({{-200.0f, 0.0f}, {200.0f, 0.0f}});
    auto pts = factory_.getPathPointsInRange();
    sf::Vector2f origin{0.0f, 0.0f};
    for (const auto& pt : pts) {
        EXPECT_LE(dist(pt, origin), RANGE + 1.0f)
            << "Point (" << pt.x << "," << pt.y << ") is outside range " << RANGE;
    }
}

// ============================================================
//  Path entirely outside range
// ============================================================

TEST_F(SpikeFactoryTest, PathOutsideRange_ReturnsEmpty) {
    // Segment far from origin — all points at distance ~283
    factory_.setPathWaypoints({{200.0f, 200.0f}, {300.0f, 200.0f}});
    auto pts = factory_.getPathPointsInRange();
    EXPECT_TRUE(pts.empty());
}

// ============================================================
//  Short segment (length < sampleStep)
// ============================================================

TEST_F(SpikeFactoryTest, ShortSegment_InRange_HasAtLeastOnePoint) {
    // Segment of length 5 (< sampleStep=10), entirely inside range
    factory_.setPathWaypoints({{0.0f, 0.0f}, {5.0f, 0.0f}});
    auto pts = factory_.getPathPointsInRange();
    EXPECT_FALSE(pts.empty());
}

// ============================================================
//  Multi-segment path: only some segments in range
// ============================================================

TEST_F(SpikeFactoryTest, MultiSegment_OnlyInRangePointsReturned) {
    // First segment: near origin (in range)
    // Second segment: far away (out of range)
    factory_.setPathWaypoints({
        {-50.0f, 0.0f},
        {50.0f,  0.0f},
        {500.0f, 0.0f},
        {600.0f, 0.0f}
    });
    auto pts = factory_.getPathPointsInRange();

    // Some points should be found (first segment)
    EXPECT_FALSE(pts.empty());
    // All returned points must be within range
    sf::Vector2f origin{0.0f, 0.0f};
    for (const auto& pt : pts) {
        EXPECT_LE(dist(pt, origin), RANGE + 1.0f);
    }
}
