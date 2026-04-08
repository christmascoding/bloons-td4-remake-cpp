#include <gtest/gtest.h>
#include "SaveManager.hpp"
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

// Unique temp directory so tests don't pollute each other
static const std::string TMP_DIR = "/tmp/bloons_test_saves/";

class SaveManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        fs::create_directories(TMP_DIR);
    }
    void TearDown() override {
        fs::remove_all(TMP_DIR);
    }

    std::string tmpPath(const std::string& name) {
        return TMP_DIR + name;
    }
};

// ============================================================
//  Basic roundtrip
// ============================================================

TEST_F(SaveManagerTest, SaveAndLoadRoundtrip_ScalarFields) {
    GameSave data;
    data.version             = 2;
    data.mapId               = 3;
    data.difficultyMultiplier = 1.5f;
    data.money               = 12345;
    data.lives               = 99;
    data.currentRound        = 7;

    std::string path = tmpPath("roundtrip.json");
    ASSERT_TRUE(SaveManager::save(data, path));

    auto loaded = SaveManager::load(path);
    ASSERT_TRUE(loaded.has_value());

    EXPECT_EQ(loaded->version,              data.version);
    EXPECT_EQ(loaded->mapId,                data.mapId);
    EXPECT_FLOAT_EQ(loaded->difficultyMultiplier, data.difficultyMultiplier);
    EXPECT_EQ(loaded->money,                data.money);
    EXPECT_EQ(loaded->lives,                data.lives);
    EXPECT_EQ(loaded->currentRound,         data.currentRound);
    EXPECT_TRUE(loaded->towers.empty());
}

TEST_F(SaveManagerTest, SaveAndLoadRoundtrip_WithTowers) {
    GameSave data;
    data.money = 500;
    data.lives = 100;
    data.currentRound = 3;
    data.mapId = 1;
    data.difficultyMultiplier = 1.0f;

    TowerSave t1;
    t1.catalogueIndex = 0;
    t1.x = 100.5f;
    t1.y = 200.0f;
    t1.upgradeLevel = 2;
    t1.targetMode = 1;
    t1.totalSpent = 800;
    data.towers.push_back(t1);

    TowerSave t2;
    t2.catalogueIndex = 4;
    t2.x = 300.0f;
    t2.y = 400.0f;
    t2.upgradeLevel = 0;
    t2.targetMode = 0;
    t2.totalSpent = 450;
    data.towers.push_back(t2);

    std::string path = tmpPath("towers.json");
    ASSERT_TRUE(SaveManager::save(data, path));

    auto loaded = SaveManager::load(path);
    ASSERT_TRUE(loaded.has_value());
    ASSERT_EQ(loaded->towers.size(), 2u);

    EXPECT_EQ(loaded->towers[0].catalogueIndex, t1.catalogueIndex);
    EXPECT_FLOAT_EQ(loaded->towers[0].x,        t1.x);
    EXPECT_FLOAT_EQ(loaded->towers[0].y,        t1.y);
    EXPECT_EQ(loaded->towers[0].upgradeLevel,   t1.upgradeLevel);
    EXPECT_EQ(loaded->towers[0].targetMode,     t1.targetMode);
    EXPECT_EQ(loaded->towers[0].totalSpent,     t1.totalSpent);
}

TEST_F(SaveManagerTest, SaveAndLoadRoundtrip_MortarTarget) {
    GameSave data;
    data.mapId = 1;
    data.difficultyMultiplier = 1.0f;
    data.money = 0;
    data.lives = 100;
    data.currentRound = 1;

    TowerSave mortar;
    mortar.catalogueIndex = 8;
    mortar.x = 150.0f;
    mortar.y = 250.0f;
    mortar.upgradeLevel = 0;
    mortar.targetMode = 0;
    mortar.totalSpent = 1000;
    mortar.hasMortarTarget = true;
    mortar.mortarTargetX = 500.5f;
    mortar.mortarTargetY = 600.25f;
    data.towers.push_back(mortar);

    std::string path = tmpPath("mortar.json");
    ASSERT_TRUE(SaveManager::save(data, path));

    auto loaded = SaveManager::load(path);
    ASSERT_TRUE(loaded.has_value());
    ASSERT_EQ(loaded->towers.size(), 1u);

    EXPECT_TRUE(loaded->towers[0].hasMortarTarget);
    EXPECT_FLOAT_EQ(loaded->towers[0].mortarTargetX, mortar.mortarTargetX);
    EXPECT_FLOAT_EQ(loaded->towers[0].mortarTargetY, mortar.mortarTargetY);
}

TEST_F(SaveManagerTest, SaveAndLoadRoundtrip_MortarWithoutTarget) {
    GameSave data;
    data.mapId = 1;
    data.difficultyMultiplier = 1.0f;
    data.money = 0;
    data.lives = 100;
    data.currentRound = 1;

    TowerSave mortar;
    mortar.catalogueIndex = 8;
    mortar.x = 150.0f;
    mortar.y = 250.0f;
    mortar.hasMortarTarget = false;
    data.towers.push_back(mortar);

    std::string path = tmpPath("mortar_notarget.json");
    ASSERT_TRUE(SaveManager::save(data, path));

    auto loaded = SaveManager::load(path);
    ASSERT_TRUE(loaded.has_value());
    ASSERT_EQ(loaded->towers.size(), 1u);
    EXPECT_FALSE(loaded->towers[0].hasMortarTarget);
}

// ============================================================
//  Error handling
// ============================================================

TEST_F(SaveManagerTest, LoadMissingFileReturnsNullopt) {
    auto result = SaveManager::load(tmpPath("does_not_exist.json"));
    EXPECT_FALSE(result.has_value());
}

TEST_F(SaveManagerTest, LoadCorruptJsonReturnsNullopt) {
    std::string path = tmpPath("corrupt.json");
    {
        std::ofstream f(path);
        f << "{ this is not valid json }";
    }
    auto result = SaveManager::load(path);
    EXPECT_FALSE(result.has_value());
}

TEST_F(SaveManagerTest, LoadMissingRequiredFieldReturnsNullopt) {
    // JSON without 'mapId' (required field)
    std::string path = tmpPath("missing_field.json");
    {
        std::ofstream f(path);
        f << R"({"version":1,"money":100,"lives":50,"currentRound":1,"towers":[]})";
    }
    auto result = SaveManager::load(path);
    EXPECT_FALSE(result.has_value());
}

TEST_F(SaveManagerTest, SaveCreatesParentDirectory) {
    std::string nestedPath = TMP_DIR + "nested/deep/save.json";

    GameSave data;
    data.mapId = 1;
    data.difficultyMultiplier = 1.0f;
    data.money = 0;
    data.lives = 100;
    data.currentRound = 0;

    EXPECT_TRUE(SaveManager::save(data, nestedPath));
    EXPECT_TRUE(fs::exists(nestedPath));
}

TEST_F(SaveManagerTest, SaveReturnsFalseForUnwritablePath) {
    // Root-owned path that a normal user cannot write to
    GameSave data;
    data.mapId = 1;
    data.difficultyMultiplier = 1.0f;

    bool result = SaveManager::save(data, "/root/cannot_write_here.json");
    // Either false is returned or the file doesn't end up created
    if (result) {
        // If it somehow succeeded (running as root), just check file exists
        EXPECT_TRUE(fs::exists("/root/cannot_write_here.json"));
        fs::remove("/root/cannot_write_here.json");
    } else {
        EXPECT_FALSE(result);
    }
}
