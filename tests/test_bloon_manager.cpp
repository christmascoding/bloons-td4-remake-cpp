#include <gtest/gtest.h>
#include "BloonManager.hpp"
#include "GameConfig.hpp"

class BloonManagerTest : public ::testing::Test {
protected:
    static void SetUpTestSuite() {
        GameConfig::instance().load("config.ini");
    }
};

// ============================================================
//  createByRank
// ============================================================

TEST_F(BloonManagerTest, CreateByRankReturnsNullForInvalidRank) {
    EXPECT_EQ(BloonManager::createByRank(-1), nullptr);
    EXPECT_EQ(BloonManager::createByRank(11), nullptr);
}

TEST_F(BloonManagerTest, CreateByRankReturnsCorrectType) {
    auto red = BloonManager::createByRank(0);
    ASSERT_NE(red, nullptr);
    EXPECT_EQ(red->getRank(), 0);
    EXPECT_EQ(red->getTypeName(), "Red");

    auto moab = BloonManager::createByRank(10);
    ASSERT_NE(moab, nullptr);
    EXPECT_EQ(moab->getRank(), 10);
    EXPECT_EQ(moab->getTypeName(), "MOAB");
}

// ============================================================
//  effectiveHpForRank
// ============================================================

// Expected values with default config (matching BloonManager.cpp comments):
//   Red=1  Blue=4  Green=11  Yellow=26  Pink=57  Black=120
//   White=246  Zebra=500  Rainbow=1010  Ceramic=2035  MOAB=4270

TEST_F(BloonManagerTest, EffectiveHpRank0_Red) {
    // Base case: rank 0 = Red (HP=1 from config)
    EXPECT_EQ(BloonManager::effectiveHpForRank(0), 1);
}

TEST_F(BloonManagerTest, EffectiveHpNegativeRank_TreatedAsRed) {
    // Negative rank should fall back to rank 0 (Red)
    EXPECT_EQ(BloonManager::effectiveHpForRank(-1), 1);
}

TEST_F(BloonManagerTest, EffectiveHpRank1_Blue) {
    // ehp(1) = hp(blue=2) + 2*ehp(0) = 2 + 2*1 = 4
    EXPECT_EQ(BloonManager::effectiveHpForRank(1), 4);
}

TEST_F(BloonManagerTest, EffectiveHpRank2_Green) {
    // ehp(2) = hp(green=3) + 2*ehp(1) = 3 + 2*4 = 11
    EXPECT_EQ(BloonManager::effectiveHpForRank(2), 11);
}

TEST_F(BloonManagerTest, EffectiveHpRank3_Yellow) {
    // ehp(3) = hp(yellow=4) + 2*ehp(2) = 4 + 2*11 = 26
    EXPECT_EQ(BloonManager::effectiveHpForRank(3), 26);
}

TEST_F(BloonManagerTest, EffectiveHpRank4_Pink) {
    // ehp(4) = hp(pink=5) + 2*ehp(3) = 5 + 2*26 = 57
    EXPECT_EQ(BloonManager::effectiveHpForRank(4), 57);
}

TEST_F(BloonManagerTest, EffectiveHpRank5_Black) {
    // ehp(5) = hp(black=6) + 2*ehp(4) = 6 + 2*57 = 120
    EXPECT_EQ(BloonManager::effectiveHpForRank(5), 120);
}

TEST_F(BloonManagerTest, EffectiveHpRank6_White) {
    // ehp(6) = hp(white=6) + 2*ehp(5) = 6 + 2*120 = 246
    EXPECT_EQ(BloonManager::effectiveHpForRank(6), 246);
}

TEST_F(BloonManagerTest, EffectiveHpRank7_Zebra) {
    // ehp(7) = hp(zebra=8) + 2*ehp(6) = 8 + 2*246 = 500
    EXPECT_EQ(BloonManager::effectiveHpForRank(7), 500);
}

TEST_F(BloonManagerTest, EffectiveHpRank8_Rainbow) {
    // ehp(8) = hp(rainbow=10) + 2*ehp(7) = 10 + 2*500 = 1010
    EXPECT_EQ(BloonManager::effectiveHpForRank(8), 1010);
}

TEST_F(BloonManagerTest, EffectiveHpRank9_Ceramic) {
    // ehp(9) = hp(ceramic=15) + 2*ehp(8) = 15 + 2*1010 = 2035
    EXPECT_EQ(BloonManager::effectiveHpForRank(9), 2035);
}

TEST_F(BloonManagerTest, EffectiveHpRank10_MOAB) {
    // ehp(10) = hp(moab=200) + 2*ehp(9) = 200 + 2*2035 = 4270
    EXPECT_EQ(BloonManager::effectiveHpForRank(10), 4270);
}

TEST_F(BloonManagerTest, EffectiveHpIsMonotonicallyIncreasing) {
    for (int rank = 1; rank <= 10; ++rank) {
        EXPECT_GT(BloonManager::effectiveHpForRank(rank),
                  BloonManager::effectiveHpForRank(rank - 1))
            << "effectiveHpForRank(" << rank << ") should be > effectiveHpForRank("
            << (rank - 1) << ")";
    }
}

// ============================================================
//  generateWaveComposition
// ============================================================

TEST_F(BloonManagerTest, WaveCompositionRound1_OnlyReds) {
    // Round 1: maxRank = 1/5 = 0 → only Red bloons
    BloonManager bm;
    auto comp = bm.generateWaveComposition(1);
    EXPECT_FALSE(comp.empty());
    for (int rank : comp) {
        EXPECT_EQ(rank, 0) << "Round 1 should only have Red bloons (rank 0)";
    }
}

TEST_F(BloonManagerTest, WaveCompositionIsSortedAscending) {
    BloonManager bm;
    for (int round : {1, 5, 10, 20}) {
        auto comp = bm.generateWaveComposition(round);
        for (size_t i = 1; i < comp.size(); ++i) {
            EXPECT_LE(comp[i - 1], comp[i])
                << "Composition for round " << round << " is not sorted at index " << i;
        }
    }
}

TEST_F(BloonManagerTest, WaveCompositionMeetsMinimumBloonCount) {
    BloonManager bm;
    for (int round : {1, 3, 5, 10, 20}) {
        int minCount = 5 + round / 2;
        auto comp = bm.generateWaveComposition(round);
        EXPECT_GE(static_cast<int>(comp.size()), minCount)
            << "Round " << round << " should have >= " << minCount << " bloons";
    }
}

TEST_F(BloonManagerTest, WaveCompositionBudgetNotExceeded) {
    BloonManager bm;
    auto& cfg = GameConfig::instance();
    float linear    = cfg.getFloat("wave.hp_linear", 5.0f);
    float quadratic = cfg.getFloat("wave.hp_quadratic", 3.0f);

    for (int round : {1, 5, 10}) {
        int budget = static_cast<int>(linear * round + quadratic * round * round);
        auto comp  = bm.generateWaveComposition(round);

        int totalEhp = 0;
        for (int rank : comp) {
            totalEhp += BloonManager::effectiveHpForRank(rank);
        }
        // Budget may be slightly over due to minimum-count padding (reds are cheap),
        // but the main composition fill must not exceed budget meaningfully.
        // Allow padding: each padding red adds 1 HP.
        int minCount = 5 + round / 2;
        EXPECT_LE(totalEhp, budget + minCount)
            << "Round " << round << " total EHP " << totalEhp
            << " exceeds budget " << budget << " + padding " << minCount;
    }
}

TEST_F(BloonManagerTest, WaveCompositionHigherRoundsUnlockHigherRanks) {
    BloonManager bm;
    auto& cfg = GameConfig::instance();
    int interval = cfg.getInt("wave.rank_unlock_interval", 5);

    // Round that unlocks Blue (rank 1): exactly interval rounds
    auto compRound5 = bm.generateWaveComposition(interval);
    bool hasHigherRank = false;
    for (int rank : compRound5) {
        if (rank > 0) {
            hasHigherRank = true;
            break;
        }
    }
    EXPECT_TRUE(hasHigherRank)
        << "Round " << interval << " should contain bloons of rank > 0";

    // Round 1 should not have higher ranks
    auto compRound1 = bm.generateWaveComposition(1);
    for (int rank : compRound1) {
        EXPECT_EQ(rank, 0) << "Round 1 should not contain rank > 0";
    }
}
