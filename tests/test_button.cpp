#include <gtest/gtest.h>
#include "Button.hpp"
#include <SFML/Graphics.hpp>

class ButtonTest : public ::testing::Test {
 protected:
  sf::Vector2f position{100.0f, 100.0f};
  sf::Vector2f size{200.0f, 50.0f};
  std::string label{"Test Button"};
  sf::Font font;

  void SetUp() override {
    // Try to load a font from common locations
    // Tests should still work even if font loading fails
    std::vector<std::string> fontPaths = {
        "bloons_td4_assets/export_all_assets/fonts/864__sans.ttf",
        "assets/fonts/default.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
    };

    for (const auto& path : fontPaths) {
      if (font.openFromFile(path)) {
        break;  // Successfully loaded
      }
    }
    // If all paths fail, font will be empty but we continue anyway
    // (SFML handles empty fonts gracefully for most operations)
  }
};

TEST_F(ButtonTest, ConstructorCreatesButton) {
  // Simply test that we can construct a button without crashing
  EXPECT_NO_THROW({
    Button button(position, size, label, font);
  });
}

TEST_F(ButtonTest, HoverDetection) {
  Button button(position, size, label, font);

  // Point inside button bounds should trigger hover
  sf::Vector2f insidePoint{150.0f, 125.0f};
  button.update(insidePoint);
  EXPECT_TRUE(button.isHovering());

  // Point outside button bounds should not hover
  sf::Vector2f outsidePoint{50.0f, 50.0f};
  button.update(outsidePoint);
  EXPECT_FALSE(button.isHovering());
}

TEST_F(ButtonTest, ClickDetection) {
  Button button(position, size, label, font);

  // Initially not clicked
  EXPECT_FALSE(button.isClicked());

  // Manually check bounds (button at position, size 200x50)
  sf::Vector2f insidePoint{150.0f, 125.0f};
  button.update(insidePoint);
  // Note: isClicked is determined by mouse button state in actual code
  // This tests the method exists and works
  EXPECT_FALSE(button.isClicked()) << "Button should not be clicked without mouse input";
}

TEST_F(ButtonTest, ResetClicked) {
  Button button(position, size, label, font);

  // Reset should not throw
  EXPECT_NO_THROW({
    button.resetClicked();
  });
}

TEST_F(ButtonTest, SetColors) {
  Button button(position, size, label, font);

  sf::Color idleColor{255, 0, 0};
  sf::Color hoverColor{0, 255, 0};
  sf::Color pressColor{0, 0, 255};

  // Setting colors should not throw
  EXPECT_NO_THROW({
    button.setIdleColor(idleColor);
    button.setHoverColor(hoverColor);
    button.setPressColor(pressColor);
    button.setTextColor(sf::Color::White);
  });
}

TEST_F(ButtonTest, SetText) {
  Button button(position, size, label, font);

  std::string newLabel{"New Label"};
  EXPECT_NO_THROW({
    button.setText(newLabel);
  });
}

TEST_F(ButtonTest, GetGlobalBounds) {
  Button button(position, size, label, font);

  sf::FloatRect bounds = button.getGlobalBounds();
  EXPECT_EQ(bounds.position, position);
  EXPECT_EQ(bounds.size, size);
}
