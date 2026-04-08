#include <gtest/gtest.h>
#include "UpgradeHUD.hpp"

// UpgradeHUD::wordWrap is a public static helper that wraps text to a
// maximum number of characters per line (splitting on whitespace).

TEST(UpgradeHUDTest, WordWrap_EmptyString) {
    EXPECT_EQ(UpgradeHUD::wordWrap("", 20), "");
}

TEST(UpgradeHUDTest, WordWrap_SingleShortWord) {
    EXPECT_EQ(UpgradeHUD::wordWrap("hello", 20), "hello");
}

TEST(UpgradeHUDTest, WordWrap_MultipleWordsFitOnOneLine) {
    std::string result = UpgradeHUD::wordWrap("hi there", 20);
    EXPECT_EQ(result, "hi there");
    // No newline expected
    EXPECT_EQ(result.find('\n'), std::string::npos);
}

TEST(UpgradeHUDTest, WordWrap_ExactLineLengthNoWrap) {
    // "abcd efgh" = 9 chars; maxCharsPerLine = 9 → fits on one line
    std::string result = UpgradeHUD::wordWrap("abcd efgh", 9);
    EXPECT_EQ(result.find('\n'), std::string::npos);
}

TEST(UpgradeHUDTest, WordWrap_WrapsWhenLineTooLong) {
    // "hello world" with maxCharsPerLine=7:
    //   line = "hello" (5), next word "world" → 5+1+5=11 > 7 → wrap
    //   result = "hello\nworld"
    std::string result = UpgradeHUD::wordWrap("hello world", 7);
    EXPECT_NE(result.find('\n'), std::string::npos);

    // First line should be "hello", second should be "world"
    auto nl = result.find('\n');
    EXPECT_EQ(result.substr(0, nl), "hello");
    EXPECT_EQ(result.substr(nl + 1), "world");
}

TEST(UpgradeHUDTest, WordWrap_MultipleWraps) {
    // "a b c d e" with maxCharsPerLine=1 → each word on its own line
    std::string result = UpgradeHUD::wordWrap("a b c d e", 1);
    // Should contain 4 newlines
    int newlines = 0;
    for (char c : result) if (c == '\n') ++newlines;
    EXPECT_EQ(newlines, 4);
}

TEST(UpgradeHUDTest, WordWrap_LongSingleWord_NotSplit) {
    // Single very long word — wordWrap splits on whitespace, so a single long
    // word cannot be split; it stays on one line.
    std::string result = UpgradeHUD::wordWrap("superlongword", 5);
    EXPECT_EQ(result, "superlongword");
    EXPECT_EQ(result.find('\n'), std::string::npos);
}

TEST(UpgradeHUDTest, WordWrap_LeadingTrailingWhitespaceIgnored) {
    // iss >> word skips leading/trailing whitespace
    std::string result = UpgradeHUD::wordWrap("  hello world  ", 20);
    EXPECT_EQ(result.find('\n'), std::string::npos);
    EXPECT_NE(result.find("hello"), std::string::npos);
    EXPECT_NE(result.find("world"), std::string::npos);
}
