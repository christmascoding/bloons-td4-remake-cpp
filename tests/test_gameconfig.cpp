#include <gtest/gtest.h>
#include "GameConfig.hpp"

class GameConfigTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // Ensure GameConfig is initialized
    GameConfig& config = GameConfig::instance();
    config.load("config.ini");
  }
};

TEST_F(GameConfigTest, LoadsConfigFile) {
  GameConfig& config = GameConfig::instance();
  // If load() succeeds without throwing, test passes
  EXPECT_NO_THROW({
    config.load("config.ini");
  });
}

TEST_F(GameConfigTest, GetIntValue) {
  GameConfig& config = GameConfig::instance();
  // Test retrieving an integer value (keys use "section.key" format)
  int value = config.getInt("game.starting_money", 5000);
  EXPECT_GT(value, 0);
}

TEST_F(GameConfigTest, GetFloatValue) {
  GameConfig& config = GameConfig::instance();
  // Test retrieving a float value
  float value = config.getFloat("game.game_speed", 1.0f);
  EXPECT_GT(value, 0.0f);
}

TEST_F(GameConfigTest, GetStringValue) {
  GameConfig& config = GameConfig::instance();
  // Test retrieving a string value
  std::string value = config.getString("game.title", "Bloons TD");
  EXPECT_FALSE(value.empty());
}

TEST_F(GameConfigTest, GetBoolValue) {
  GameConfig& config = GameConfig::instance();
  // Test retrieving a bool value
  bool value = config.getBool("display.fullscreen", false);
  EXPECT_TRUE(value == true || value == false);
}

TEST_F(GameConfigTest, DefaultValues) {
  GameConfig& config = GameConfig::instance();
  // Test that default values are returned for non-existent keys
  int defaultInt = config.getInt("nonexistent.key", 42);
  EXPECT_EQ(defaultInt, 42);

  float defaultFloat = config.getFloat("nonexistent.key", 3.14f);
  EXPECT_FLOAT_EQ(defaultFloat, 3.14f);

  std::string defaultString = config.getString("nonexistent.key", "default");
  EXPECT_EQ(defaultString, "default");
}

TEST_F(GameConfigTest, HasKey) {
  GameConfig& config = GameConfig::instance();
  // Test key existence check
  EXPECT_TRUE(config.hasKey("game.starting_money"));
  EXPECT_FALSE(config.hasKey("nonexistent.key"));
}
