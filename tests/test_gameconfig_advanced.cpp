#include <gtest/gtest.h>
#include "GameConfig.hpp"
#include <filesystem>
#include <cmath>

namespace fs = std::filesystem;

class GameConfigAdvancedTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Reload clean config before each test so setter tests don't interfere
        GameConfig::instance().load("config.ini");
    }
};

// ============================================================
//  In-memory setters
// ============================================================

TEST_F(GameConfigAdvancedTest, SetAndGetInt) {
    auto& cfg = GameConfig::instance();
    cfg.setInt("test.set_int", 777);
    EXPECT_EQ(cfg.getInt("test.set_int", 0), 777);
}

TEST_F(GameConfigAdvancedTest, SetAndGetFloat) {
    auto& cfg = GameConfig::instance();
    cfg.setFloat("test.set_float", 3.14f);
    EXPECT_FLOAT_EQ(cfg.getFloat("test.set_float", 0.0f), 3.14f);
}

TEST_F(GameConfigAdvancedTest, SetAndGetString) {
    auto& cfg = GameConfig::instance();
    cfg.setString("test.set_string", "hello");
    EXPECT_EQ(cfg.getString("test.set_string", ""), "hello");
}

TEST_F(GameConfigAdvancedTest, SetAndGetBool_True) {
    auto& cfg = GameConfig::instance();
    cfg.setBool("test.set_bool_true", true);
    EXPECT_TRUE(cfg.getBool("test.set_bool_true", false));
}

TEST_F(GameConfigAdvancedTest, SetAndGetBool_False) {
    auto& cfg = GameConfig::instance();
    cfg.setBool("test.set_bool_false", false);
    EXPECT_FALSE(cfg.getBool("test.set_bool_false", true));
}

TEST_F(GameConfigAdvancedTest, SetIntOverwritesExistingKey) {
    auto& cfg = GameConfig::instance();
    int original = cfg.getInt("game.starting_money", -1);
    ASSERT_GT(original, 0);

    cfg.setInt("game.starting_money", 99);
    EXPECT_EQ(cfg.getInt("game.starting_money"), 99);
}

TEST_F(GameConfigAdvancedTest, SetCreatesHasKey) {
    auto& cfg = GameConfig::instance();
    EXPECT_FALSE(cfg.hasKey("test.brand_new_key"));
    cfg.setString("test.brand_new_key", "value");
    EXPECT_TRUE(cfg.hasKey("test.brand_new_key"));
}

// ============================================================
//  scaledCost
// ============================================================

TEST_F(GameConfigAdvancedTest, ScaledCostDefaultMultiplierIsOne) {
    auto& cfg = GameConfig::instance();
    cfg.setDifficultyMultiplier(1.0f);
    EXPECT_EQ(cfg.scaledCost(100), 100);
    EXPECT_EQ(cfg.scaledCost(0), 0);
}

TEST_F(GameConfigAdvancedTest, ScaledCostWithDoubleMultiplier) {
    auto& cfg = GameConfig::instance();
    cfg.setDifficultyMultiplier(2.0f);
    EXPECT_EQ(cfg.scaledCost(100), 200);
    EXPECT_EQ(cfg.scaledCost(500), 1000);
}

TEST_F(GameConfigAdvancedTest, ScaledCostWithFractionalMultiplier) {
    auto& cfg = GameConfig::instance();
    cfg.setDifficultyMultiplier(1.5f);
    // scaledCost truncates via static_cast<int>
    EXPECT_EQ(cfg.scaledCost(100), 150);
}

// ============================================================
//  Atomic speed multiplier
// ============================================================

TEST_F(GameConfigAdvancedTest, SpeedMultiplierDefaultIsOne) {
    auto& cfg = GameConfig::instance();
    cfg.setSpeedMultiplier(1.0f);
    EXPECT_FLOAT_EQ(cfg.getSpeedMultiplier(), 1.0f);
}

TEST_F(GameConfigAdvancedTest, SpeedMultiplierSetAndGet) {
    auto& cfg = GameConfig::instance();
    cfg.setSpeedMultiplier(3.0f);
    EXPECT_FLOAT_EQ(cfg.getSpeedMultiplier(), 3.0f);

    cfg.setSpeedMultiplier(1.0f); // restore
}

// ============================================================
//  Atomic difficulty multiplier
// ============================================================

TEST_F(GameConfigAdvancedTest, DifficultyMultiplierDefaultIsOne) {
    auto& cfg = GameConfig::instance();
    cfg.setDifficultyMultiplier(1.0f);
    EXPECT_FLOAT_EQ(cfg.getDifficultyMultiplier(), 1.0f);
}

TEST_F(GameConfigAdvancedTest, DifficultyMultiplierSetAndGet) {
    auto& cfg = GameConfig::instance();
    cfg.setDifficultyMultiplier(1.5f);
    EXPECT_FLOAT_EQ(cfg.getDifficultyMultiplier(), 1.5f);

    cfg.setDifficultyMultiplier(1.0f); // restore
}

// ============================================================
//  Save / reload roundtrip
// ============================================================

TEST_F(GameConfigAdvancedTest, SaveAndReloadPreservesValues) {
    auto& cfg = GameConfig::instance();

    cfg.setInt("test.save_roundtrip_int", 42);
    cfg.setString("test.save_roundtrip_str", "persist_me");
    cfg.setFloat("test.save_roundtrip_float", 2.71828f);

    std::string tmpFile = "/tmp/bloons_test_config_save.ini";
    ASSERT_TRUE(cfg.save(tmpFile));

    // Clobber in-memory values
    cfg.setInt("test.save_roundtrip_int", 0);
    cfg.setString("test.save_roundtrip_str", "");
    cfg.setFloat("test.save_roundtrip_float", 0.0f);

    // Reload from saved file
    ASSERT_TRUE(cfg.load(tmpFile));
    EXPECT_EQ(cfg.getInt("test.save_roundtrip_int", -1), 42);
    EXPECT_EQ(cfg.getString("test.save_roundtrip_str", ""), "persist_me");
    EXPECT_NEAR(cfg.getFloat("test.save_roundtrip_float", 0.0f), 2.71828f, 0.0001f);

    // Cleanup
    cfg.load("config.ini");
    fs::remove(tmpFile);
}
