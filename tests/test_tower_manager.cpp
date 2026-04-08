#include <gtest/gtest.h>
#include "TowerManager.hpp"
#include "BananaFarm.hpp"
#include "Map.hpp"
#include "GameConfig.hpp"

class TowerManagerTest : public ::testing::Test {
protected:
    static void SetUpTestSuite() {
        GameConfig::instance().load("config.ini");
    }

    void TearDown() override {
        // Clear kills all tower threads
        tm_.clear();
    }

    TowerManager tm_;
    // Map(1) without calling load() — safe when skipValidation=true
    Map dummyMap_{1};
};

// ============================================================
//  Basic empty-manager properties
// ============================================================

TEST_F(TowerManagerTest, InitialCountIsZero) {
    EXPECT_EQ(tm_.count(), 0);
}

TEST_F(TowerManagerTest, CollectBananaIncome_EmptyManagerReturnsZero) {
    EXPECT_EQ(tm_.collectBananaIncome(), 0);
}

TEST_F(TowerManagerTest, HasSpaceAt_EmptyManagerAlwaysTrue) {
    EXPECT_TRUE(tm_.hasSpaceAt({0.0f, 0.0f}, 30.0f));
    EXPECT_TRUE(tm_.hasSpaceAt({999.0f, 999.0f}, 30.0f));
}

TEST_F(TowerManagerTest, GetTowerAt_EmptyManagerReturnsNull) {
    EXPECT_EQ(tm_.getTowerAt({100.0f, 100.0f}, 30.0f), nullptr);
}

// ============================================================
//  BananaFarm income (no assets/threads needed for pure logic)
// ============================================================

TEST_F(TowerManagerTest, BananaFarm_IncomePerRound_DefaultTier) {
    // Config default: income_per_round = 80
    BananaFarm farm;
    EXPECT_EQ(farm.getIncomePerRound(), 80);
}

TEST_F(TowerManagerTest, BananaFarm_IncomePerRound_Tier1) {
    BananaFarm farm;
    farm.applyUpgrade(1);
    EXPECT_EQ(farm.getIncomePerRound(), 120);
}

TEST_F(TowerManagerTest, BananaFarm_IncomePerRound_Tier2) {
    BananaFarm farm;
    farm.applyUpgrade(2);
    EXPECT_EQ(farm.getIncomePerRound(), 250);
}

TEST_F(TowerManagerTest, BananaFarm_IncomePerRound_Tier3) {
    BananaFarm farm;
    farm.applyUpgrade(3);
    EXPECT_EQ(farm.getIncomePerRound(), 500);
}

TEST_F(TowerManagerTest, BananaFarm_IncomePerRound_Tier4) {
    BananaFarm farm;
    farm.applyUpgrade(4);
    EXPECT_EQ(farm.getIncomePerRound(), 2000);
}

// ============================================================
//  hasSpaceAt with placed BananaFarms
//  (BananaFarm has a safe attackLoop — just sleeps until killed)
// ============================================================

TEST_F(TowerManagerTest, HasSpaceAt_TooCloseToExistingTower) {
    auto farm = TowerManager::createTower(11); // index 11 = BananaFarm
    ASSERT_NE(farm, nullptr);
    ASSERT_TRUE(tm_.placeTower(std::move(farm), {100.0f, 100.0f}, dummyMap_, true));
    EXPECT_EQ(tm_.count(), 1);

    // Position within 30px → no space
    EXPECT_FALSE(tm_.hasSpaceAt({105.0f, 100.0f}, 30.0f));
}

TEST_F(TowerManagerTest, HasSpaceAt_FarEnoughFromExistingTower) {
    auto farm = TowerManager::createTower(11);
    ASSERT_NE(farm, nullptr);
    ASSERT_TRUE(tm_.placeTower(std::move(farm), {100.0f, 100.0f}, dummyMap_, true));

    // Position > 30px away → has space
    EXPECT_TRUE(tm_.hasSpaceAt({200.0f, 100.0f}, 30.0f));
}

TEST_F(TowerManagerTest, HasSpaceAt_ExactBoundaryDistance) {
    auto farm = TowerManager::createTower(11);
    ASSERT_NE(farm, nullptr);
    ASSERT_TRUE(tm_.placeTower(std::move(farm), {0.0f, 0.0f}, dummyMap_, true));

    // Exactly at minDist = 30.0 → should NOT have space (dist < minDist is false,
    // i.e. dist == minDist is allowed). Check boundary.
    // dist(0,0) to (30,0) = 30.0 → not < 30 → hasSpaceAt returns true
    EXPECT_TRUE(tm_.hasSpaceAt({30.0f, 0.0f}, 30.0f));

    // dist = 29.9 → < 30 → no space
    EXPECT_FALSE(tm_.hasSpaceAt({29.9f, 0.0f}, 30.0f));
}

// ============================================================
//  collectBananaIncome with placed farms
// ============================================================

TEST_F(TowerManagerTest, CollectBananaIncome_SingleFarm) {
    auto farm = TowerManager::createTower(11);
    ASSERT_NE(farm, nullptr);
    ASSERT_TRUE(tm_.placeTower(std::move(farm), {100.0f, 100.0f}, dummyMap_, true));

    // Should get the base income of 80
    EXPECT_EQ(tm_.collectBananaIncome(), 80);
}

TEST_F(TowerManagerTest, CollectBananaIncome_MultipleFarms) {
    for (float x : {100.0f, 200.0f, 300.0f}) {
        auto farm = TowerManager::createTower(11);
        ASSERT_NE(farm, nullptr);
        ASSERT_TRUE(tm_.placeTower(std::move(farm), {x, 100.0f}, dummyMap_, true));
    }
    // 3 farms × 80 = 240
    EXPECT_EQ(tm_.collectBananaIncome(), 240);
}

// ============================================================
//  Tower::getSellValue
// ============================================================

TEST_F(TowerManagerTest, SellValue_SixtyPercentOfTotalSpent) {
    BananaFarm farm;
    farm.addSpent(1000);
    // 60% of 1000 = 600
    EXPECT_EQ(farm.getSellValue(), 600);
}

TEST_F(TowerManagerTest, SellValue_ZeroSpentIsZero) {
    BananaFarm farm;
    EXPECT_EQ(farm.getSellValue(), 0);
}
