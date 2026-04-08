#include "UpgradeHUD.hpp"
#include "AssetManager.hpp"
#include <sstream>
#include <cmath>
#include <algorithm>

// ============================================================
//  Constants
// ============================================================

namespace {
// Panel colours (top/bottom for gradient)
constexpr sf::Color BG_TOP = sf::Color(25, 45, 70, 240);
constexpr sf::Color BG_BOT = sf::Color(15, 30, 50, 250);
constexpr sf::Color LEFT_TOP = sf::Color(35, 70, 130, 255);
constexpr sf::Color LEFT_BOT = sf::Color(25, 55, 105, 255);
constexpr sf::Color MID_TOP = sf::Color(50, 60, 85, 255);
constexpr sf::Color MID_BOT = sf::Color(35, 45, 65, 255);
constexpr sf::Color GREEN_TOP = sf::Color(40, 120, 55, 255);
constexpr sf::Color GREEN_BOT = sf::Color(25, 90, 38, 255);
constexpr sf::Color RED_TOP = sf::Color(120, 40, 40, 255);
constexpr sf::Color RED_BOT = sf::Color(90, 25, 25, 255);
constexpr sf::Color GOLD_TOP = sf::Color(150, 120, 30, 255);
constexpr sf::Color GOLD_BOT = sf::Color(110, 90, 20, 255);

const sf::Color TEXT_WHITE = sf::Color(240, 240, 240);
const sf::Color TEXT_YELLOW = sf::Color(255, 220, 60);
const sf::Color TEXT_GRAY = sf::Color(160, 160, 180);
const sf::Color TEXT_GREEN = sf::Color(140, 240, 140);
const sf::Color TEXT_RED = sf::Color(255, 120, 120);

// Targeting button labels
constexpr const char* TARGET_LABELS[4] = {"First", "Last", "Strong", "Weak"};

// Arrow glyph
constexpr const char* ARROW = ">";
}  // namespace

// ============================================================
//  Init
// ============================================================

void UpgradeHUD::init(float x, float y, float w, float h, const sf::Font& font) {
    _x = x;
    _y = y;
    _w = w;
    _h = h;
    _font = font;
    _fontLoaded = true;

    // Compute panel rects
    const float pad = 6.0f;
    const float arrowW = 28.0f;
    float panelW = (_w - 2.0f * pad - 2.0f * arrowW) / 3.0f;

    _leftRect = sf::FloatRect(sf::Vector2f{_x + pad, _y + pad}, sf::Vector2f{panelW, _h - 2.0f * pad});
    _midRect = sf::FloatRect(sf::Vector2f{_x + pad + panelW + arrowW, _y + pad}, sf::Vector2f{panelW, _h - 2.0f * pad});
    _rightRect = sf::FloatRect(sf::Vector2f{_x + pad + 2.0f * panelW + 2.0f * arrowW, _y + pad},
                               sf::Vector2f{panelW, _h - 2.0f * pad});

    // Sell button (bottom-right of left panel)
    float sellW = 90.0f, sellH = 28.0f;
    float sellX = _leftRect.position.x + _leftRect.size.x - sellW - 6.0f;
    float sellY = _leftRect.position.y + _leftRect.size.y - sellH - 6.0f;
    _sellRect = sf::FloatRect(sf::Vector2f{sellX, sellY}, sf::Vector2f{sellW, sellH});

    // Targeting buttons (row inside left panel)
    float btnW = (_leftRect.size.x - 12.0f) / 4.0f;
    float btnH = 22.0f;
    float btnY = _leftRect.position.y + 54.0f;
    for (int i = 0; i < 4; ++i) {
        float btnX = _leftRect.position.x + 6.0f + i * btnW;
        _targetRects[i] = sf::FloatRect(sf::Vector2f{btnX, btnY}, sf::Vector2f{btnW - 2.0f, btnH});
    }

    // Manual aim button (replaces targeting row for MortarTower)
    _manualAimRect =
        sf::FloatRect(sf::Vector2f{_leftRect.position.x + 6.0f, btnY}, sf::Vector2f{_leftRect.size.x - 12.0f, btnH});
}

// ============================================================
//  Visibility
// ============================================================

void UpgradeHUD::show(Tower* tower, int currentMoney) {
    _tower = tower;
    _money = currentMoney;
    _visible = true;
    _pendingUpgrade = false;
    _pendingSell = false;
    _pendingTargetModeChanged = false;
    _pendingSetManualAim = false;
}

void UpgradeHUD::hide() {
    _visible = false;
    _tower = nullptr;
    _pendingUpgrade = false;
    _pendingSell = false;
    _pendingTargetModeChanged = false;
    _pendingSetManualAim = false;
}

// ============================================================
//  Input
// ============================================================

void UpgradeHUD::feedMousePosition(sf::Vector2f pos) {
    _mousePos = pos;

    if (!_visible || !_tower)
        return;

    _rightHovered = _rightRect.contains(pos);
    _sellHovered = _sellRect.contains(pos);
    _manualAimHovered = _tower && _tower->supportsManualAim() && _manualAimRect.contains(pos);
    _hoveredTarget = -1;
    if (_tower && _tower->supportsTargetMode()) {
        for (int i = 0; i < 4; ++i) {
            if (_targetRects[i].contains(pos)) {
                _hoveredTarget = i;
                break;
            }
        }
    }
}

void UpgradeHUD::feedClick(sf::Vector2f pos) {
    if (!_visible || !_tower)
        return;

    // Buy next upgrade
    if (_rightRect.contains(pos)) {
        int level = _tower->getUpgradeLevel();
        int maxLevel = _tower->getMaxUpgrades();
        if (level < maxLevel) {
            _pendingUpgrade = true;
        }
        return;
    }

    // Sell
    if (_sellRect.contains(pos)) {
        _pendingSell = true;
        return;
    }

    // Manual aim button (MortarTower)
    if (_tower->supportsManualAim() && _manualAimRect.contains(pos)) {
        _pendingSetManualAim = true;
        return;
    }

    // Targeting mode buttons (not shown for player-aimed towers)
    if (_tower->supportsTargetMode()) {
        for (int i = 0; i < 4; ++i) {
            if (_targetRects[i].contains(pos)) {
                _pendingTargetMode = static_cast<TargetMode>(i);
                _pendingTargetModeChanged = true;
                return;
            }
        }
    }
}

// ============================================================
//  Event polling
// ============================================================

bool UpgradeHUD::pollUpgradePurchased() {
    bool v = _pendingUpgrade;
    _pendingUpgrade = false;
    return v;
}

bool UpgradeHUD::pollSell() {
    bool v = _pendingSell;
    _pendingSell = false;
    return v;
}

bool UpgradeHUD::pollTargetModeChanged(TargetMode& newMode) {
    if (_pendingTargetModeChanged) {
        newMode = _pendingTargetMode;
        _pendingTargetModeChanged = false;
        return true;
    }
    return false;
}

bool UpgradeHUD::pollSetManualAim() {
    bool v = _pendingSetManualAim;
    _pendingSetManualAim = false;
    return v;
}

// ============================================================
//  Drawing helpers
// ============================================================

void UpgradeHUD::drawGradientRect(sf::RenderWindow& window, sf::FloatRect rect, sf::Color topColor,
                                  sf::Color bottomColor) {
    sf::VertexArray quad(sf::PrimitiveType::TriangleStrip, 4);
    quad[0].position = {rect.position.x, rect.position.y};
    quad[0].color = topColor;
    quad[1].position = {rect.position.x + rect.size.x, rect.position.y};
    quad[1].color = topColor;
    quad[2].position = {rect.position.x, rect.position.y + rect.size.y};
    quad[2].color = bottomColor;
    quad[3].position = {rect.position.x + rect.size.x, rect.position.y + rect.size.y};
    quad[3].color = bottomColor;
    window.draw(quad);
}

void UpgradeHUD::drawArrow(sf::RenderWindow& window, float cx, float cy) {
    if (!_fontLoaded)
        return;
    sf::Text arrow(_font);
    arrow.setString(">");
    arrow.setCharacterSize(22);
    arrow.setFillColor(sf::Color(160, 200, 255, 180));
    sf::FloatRect lb = arrow.getLocalBounds();
    arrow.setOrigin({lb.size.x / 2.0f, lb.size.y / 2.0f});
    arrow.setPosition({cx, cy - lb.size.y / 2.0f});
    window.draw(arrow);
}

std::string UpgradeHUD::wordWrap(const std::string& text, size_t maxCharsPerLine) {
    std::string result;
    std::string line;
    std::istringstream iss(text);
    std::string word;
    while (iss >> word) {
        if (!line.empty() && line.size() + 1 + word.size() > maxCharsPerLine) {
            if (!result.empty())
                result += '\n';
            result += line;
            line = word;
        } else {
            if (!line.empty())
                line += ' ';
            line += word;
        }
    }
    if (!line.empty()) {
        if (!result.empty())
            result += '\n';
        result += line;
    }
    return result;
}

void UpgradeHUD::drawPanel(sf::RenderWindow& window, sf::FloatRect rect, sf::Color bgTop, sf::Color bgBottom,
                           const std::string& title, const std::string& body, const std::string& footer,
                           sf::Color footerColor, bool dimmed) {
    // Background gradient
    drawGradientRect(window, rect, bgTop, bgBottom);

    // Thin outline
    sf::RectangleShape outline;
    outline.setPosition(rect.position);
    outline.setSize(rect.size);
    outline.setFillColor(sf::Color::Transparent);
    outline.setOutlineColor(dimmed ? sf::Color(80, 80, 100, 180) : sf::Color(120, 160, 220, 200));
    outline.setOutlineThickness(1.5f);
    window.draw(outline);

    if (!_fontLoaded)
        return;

    const float innerX = rect.position.x + 10.0f;
    const float innerW = rect.size.x - 20.0f;

    // Title
    if (!title.empty()) {
        sf::Text t(_font);
        t.setString(title);
        t.setCharacterSize(15);
        t.setFillColor(dimmed ? TEXT_GRAY : TEXT_WHITE);
        t.setStyle(sf::Text::Bold);
        t.setPosition({innerX, rect.position.y + 10.0f});
        window.draw(t);
    }

    // Body (word-wrapped)
    if (!body.empty()) {
        sf::Text b(_font);
        b.setString(wordWrap(body, 28));
        b.setCharacterSize(12);
        b.setFillColor(dimmed ? sf::Color(120, 120, 140) : TEXT_GRAY);
        b.setPosition({innerX, rect.position.y + 32.0f});
        window.draw(b);
    }

    // Footer (pinned to bottom of panel)
    if (!footer.empty()) {
        sf::Text f(_font);
        f.setString(footer);
        f.setCharacterSize(13);
        f.setFillColor(footerColor);
        f.setStyle(sf::Text::Bold);
        sf::FloatRect lb = f.getLocalBounds();
        f.setPosition({rect.position.x + rect.size.x - lb.size.x - 10.0f, rect.position.y + rect.size.y - 22.0f});
        window.draw(f);
    }
}

// ============================================================
//  Main draw
// ============================================================

void UpgradeHUD::draw(sf::RenderWindow& window) {
    if (!_visible || !_tower)
        return;

    const int level = _tower->getUpgradeLevel();
    const int maxLevel = _tower->getMaxUpgrades();
    const int nextTier = level + 1;
    const bool canBuy = (level < maxLevel);
    const int nextCost = canBuy ? _tower->getUpgradeCost(nextTier) : 0;
    const bool afford = canBuy && (_money >= nextCost);

    // ---- Overall background strip ----
    drawGradientRect(window, {sf::Vector2f{_x, _y}, sf::Vector2f{_w, _h}}, BG_TOP, BG_BOT);

    // ---- LEFT PANEL – tower info ----
    drawGradientRect(window, _leftRect, LEFT_TOP, LEFT_BOT);
    {
        sf::RectangleShape outline;
        outline.setPosition(_leftRect.position);
        outline.setSize(_leftRect.size);
        outline.setFillColor(sf::Color::Transparent);
        outline.setOutlineColor(sf::Color(100, 150, 220, 200));
        outline.setOutlineThickness(1.5f);
        window.draw(outline);
    }

    if (_fontLoaded) {
        // Tower name
        {
            sf::Text nameText(_font);
            nameText.setString(_tower->getName());
            nameText.setCharacterSize(16);
            nameText.setFillColor(TEXT_WHITE);
            nameText.setStyle(sf::Text::Bold);
            nameText.setPosition({_leftRect.position.x + 8.0f, _leftRect.position.y + 8.0f});
            window.draw(nameText);
        }
        // Level badge (right-aligned in left panel)
        {
            sf::Text lvlText(_font);
            lvlText.setString("Lvl " + std::to_string(level));
            lvlText.setCharacterSize(13);
            lvlText.setFillColor(TEXT_YELLOW);
            sf::FloatRect lb = lvlText.getLocalBounds();
            lvlText.setPosition(
                {_leftRect.position.x + _leftRect.size.x - lb.size.x - 8.0f, _leftRect.position.y + 10.0f});
            window.draw(lvlText);
        }

        if (_tower->supportsManualAim()) {
            // Manual aim button for MortarTower (replaces targeting row)
            {
                sf::Color btnFill = _manualAimHovered ? sf::Color(60, 130, 180) : sf::Color(40, 95, 140);
                sf::RectangleShape btn;
                btn.setPosition(_manualAimRect.position);
                btn.setSize(_manualAimRect.size);
                btn.setFillColor(btnFill);
                btn.setOutlineColor(sf::Color(80, 160, 220));
                btn.setOutlineThickness(1.0f);
                window.draw(btn);

                sf::Text btnLabel(_font);
                btnLabel.setString("Set Target");
                btnLabel.setCharacterSize(10);
                btnLabel.setFillColor(sf::Color::White);
                sf::FloatRect lb = btnLabel.getLocalBounds();
                btnLabel.setPosition({_manualAimRect.position.x + (_manualAimRect.size.x - lb.size.x) / 2.0f,
                                      _manualAimRect.position.y + (_manualAimRect.size.y - lb.size.y) / 2.0f - 2.0f});
                window.draw(btnLabel);
            }
        } else if (_tower->supportsTargetMode()) {
            // "Targeting:" label
            {
                sf::Text tLabel(_font);
                tLabel.setString("Target:");
                tLabel.setCharacterSize(12);
                tLabel.setFillColor(TEXT_GRAY);
                tLabel.setPosition({_leftRect.position.x + 8.0f, _leftRect.position.y + 35.0f});
                window.draw(tLabel);
            }

            // Targeting mode buttons
            TargetMode curMode = _tower->getTargetMode();
            for (int i = 0; i < 4; ++i) {
                bool active = (static_cast<int>(curMode) == i);
                bool hovered = (_hoveredTarget == i);

                sf::Color btnFill = active    ? sf::Color(50, 160, 70)
                                    : hovered ? sf::Color(60, 100, 160)
                                              : sf::Color(40, 70, 110);
                sf::RectangleShape btn;
                btn.setPosition(_targetRects[i].position);
                btn.setSize(_targetRects[i].size);
                btn.setFillColor(btnFill);
                btn.setOutlineColor(active ? sf::Color(100, 220, 120) : sf::Color(70, 110, 170));
                btn.setOutlineThickness(1.0f);
                window.draw(btn);

                sf::Text btnLabel(_font);
                btnLabel.setString(TARGET_LABELS[i]);
                btnLabel.setCharacterSize(10);
                btnLabel.setFillColor(active ? sf::Color::White : TEXT_GRAY);
                sf::FloatRect lb = btnLabel.getLocalBounds();
                btnLabel.setPosition({_targetRects[i].position.x + (_targetRects[i].size.x - lb.size.x) / 2.0f,
                                      _targetRects[i].position.y + (_targetRects[i].size.y - lb.size.y) / 2.0f - 2.0f});
                window.draw(btnLabel);
            }
        }

        // Shots count
        {
            sf::Text popsText(_font);
            popsText.setString("Pops: " + std::to_string(_tower->getPopCount()));
            popsText.setCharacterSize(12);
            popsText.setFillColor(TEXT_GRAY);
            popsText.setPosition({_leftRect.position.x + 8.0f, _leftRect.position.y + 82.0f});
            window.draw(popsText);
        }

        // Sell button
        {
            sf::Color sellFill = _sellHovered ? sf::Color(200, 55, 55) : sf::Color(170, 35, 35);
            sf::RectangleShape sellBg;
            sellBg.setPosition(_sellRect.position);
            sellBg.setSize(_sellRect.size);
            sellBg.setFillColor(sellFill);
            sellBg.setOutlineColor(sf::Color(220, 80, 80));
            sellBg.setOutlineThickness(1.5f);
            window.draw(sellBg);

            sf::Text sellLabel(_font);
            sellLabel.setString("Sell $" + std::to_string(_tower->getSellValue()));
            sellLabel.setCharacterSize(12);
            sellLabel.setFillColor(sf::Color::White);
            sellLabel.setStyle(sf::Text::Bold);
            sf::FloatRect lb = sellLabel.getLocalBounds();
            sellLabel.setPosition({_sellRect.position.x + (_sellRect.size.x - lb.size.x) / 2.0f,
                                   _sellRect.position.y + (_sellRect.size.y - lb.size.y) / 2.0f - 2.0f});
            window.draw(sellLabel);
        }
    }

    // ---- ARROWS ----
    const float midY = _y + _h / 2.0f;
    drawArrow(window, _midRect.position.x - 14.0f, midY);
    drawArrow(window, _rightRect.position.x - 14.0f, midY);

    // ---- MIDDLE PANEL – last bought upgrade ----
    if (level == 0) {
        drawPanel(window, _midRect, MID_TOP, MID_BOT, "No Upgrades Yet", "This tower has not been upgraded.", "",
                  TEXT_GRAY, true);
    } else {
        drawPanel(window, _midRect, MID_TOP, MID_BOT, _tower->getUpgradeName(level),
                  _tower->getUpgradeDescription(level), "Already Bought", TEXT_GREEN, true);
    }

    // ---- RIGHT PANEL – next upgrade ----
    if (!canBuy) {
        // Fully upgraded
        drawPanel(window, _rightRect, GOLD_TOP, GOLD_BOT, "FULLY UPGRADED",
                  "This tower has reached its maximum potential!", "MAX", TEXT_YELLOW);
    } else {
        // Show buy panel – green if affordable, reddish if not
        sf::Color rTop = afford ? GREEN_TOP : RED_TOP;
        sf::Color rBot = afford ? GREEN_BOT : RED_BOT;
        if (_rightHovered && afford) {
            rTop = sf::Color(55, 145, 65, 255);
            rBot = sf::Color(38, 110, 48, 255);
        }
        std::string footer = "Buy: $" + std::to_string(nextCost);
        drawPanel(window, _rightRect, rTop, rBot, _tower->getUpgradeName(nextTier),
                  _tower->getUpgradeDescription(nextTier), footer, afford ? TEXT_YELLOW : TEXT_RED);
    }
}
