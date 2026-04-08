#include "GameHUD.hpp"
#include "AssetManager.hpp"
#include <iostream>
#include <algorithm>
#include <chrono>

// ============================================================
//  Tower catalogue – order matches the BTD4 sidebar grid
// ============================================================
static const std::vector<TowerInfo> TOWER_CATALOGUE = {
    {"Dart Monkey", 215, "bloonstd4_fla_btn_dart_372", "DartMonkey"},
    {"Tack Shooter", 360, "bloonstd4_fla_btn_tack_376", "TackTower"},
    {"Boomerang", 430, "bloonstd4_fla_btn_boomer_379", "BoomerangMonkey"},
    {"Bomb Tower", 700, "bloonstd4_fla_btn_bomb_382", "CannonTower"},
    {"Ice Tower", 380, "bloonstd4_fla_btn_ice_387", "IceTower"},
    {"Glue Gunner", 325, "bloonstd4_fla_btn_gluegunner_400", "GlueMonkey"},
    {"Super Monkey", 4000, "bloonstd4_fla_btn_super_385", "SuperMonkey"},
    {"Monkey Beacon", 1500, "bloonstd4_fla_btn_beacon_394", "MonkeyBeacon"},
    {"Mortar Tower", 750, "bloonstd4_fla_btn_mortar_397", "MortarTower"},
    {"Monkey Ace", 950, "bloonstd4_fla_btn_ace_416", "MonkeyAce"},
    {"Wizard", 450, "bloonstd4_fla_btn_wizard_421", "MonkeyWizard"},
    {"Banana Farm", 1100, "bloonstd4_fla_btn_farm_391", "BananaFarm"},
    {"Spike Factory", 750, "bloonstd4_fla_btn_road_410", "SpikeFactory"},
    {"Dartling Gun", 2000, "bloonstd4_fla_btn_dartling_424", "DartlingGun"},
    {"Monkey Buccaneer", 595, "bloonstd4_fla_btn_buccaneer_406", "Ship"},
};

// ============================================================
//  Construction / Destruction
// ============================================================

GameHUD::GameHUD() {
    // Default constructor - Text members will be initialized in init()
}

GameHUD::~GameHUD() {
    stopUIThread();
}

// ============================================================
//  Lifecycle
// ============================================================

void GameHUD::init(float sidebarX, float sidebarWidth, float viewHeight, float viewTop) {
    _sidebarX = sidebarX;
    _sidebarW = sidebarWidth;
    _windowH = viewHeight;
    _viewTop = viewTop;

    // Load font (reuse if already in AssetManager)
    try {
        _font = AssetManager::getFont("default");
        _fontLoaded = true;
    } catch (...) {
        _fontLoaded = false;
        std::cerr << "GameHUD: no default font available" << std::endl;
    }

    loadTowerButtons();
    buildLayout();
}

void GameHUD::startUIThread() {
    if (_running.load())
        return;
    _running.store(true);
    _uiThread = std::thread(&GameHUD::uiThreadLoop, this);
}

void GameHUD::stopUIThread() {
    _running.store(false);
    if (_uiThread.joinable()) {
        _uiThread.join();
    }
}

// ============================================================
//  Input feed  (called from main / render thread)
// ============================================================

void GameHUD::feedMousePosition(const sf::Vector2f& pos) {
    std::lock_guard<std::mutex> lock(_mutex);
    _mousePos = pos;
}

void GameHUD::feedClick(const sf::Vector2f& pos) {
    std::lock_guard<std::mutex> lock(_mutex);
    _clickPending = true;
    _clickPos = pos;
    _mouseDown = true;
}

void GameHUD::feedRelease() {
    std::lock_guard<std::mutex> lock(_mutex);
    _mouseDown = false;
}

// ============================================================
//  Game-state setters  (called from logic thread)
// ============================================================

void GameHUD::setMoney(int money) {
    std::lock_guard<std::mutex> lock(_mutex);
    _money = money;
}

void GameHUD::setLives(int lives) {
    std::lock_guard<std::mutex> lock(_mutex);
    _lives = lives;
}

void GameHUD::setRound(int current, int total) {
    std::lock_guard<std::mutex> lock(_mutex);
    _curRound = current;
    _totalRounds = total;
}

void GameHUD::setDifficulty(const std::string& diff) {
    std::lock_guard<std::mutex> lock(_mutex);
    _difficulty = diff;
}

void GameHUD::setMessage(const std::string& msg) {
    std::lock_guard<std::mutex> lock(_mutex);
    _message = msg;
}

void GameHUD::setRoundActive(bool active) {
    std::lock_guard<std::mutex> lock(_mutex);
    _roundActive = active;
}

void GameHUD::setSandboxMode(bool sandbox) {
    std::lock_guard<std::mutex> lock(_mutex);
    _sandboxMode = sandbox;
}

// ============================================================
//  Event polling  (called from logic thread)
// ============================================================

int GameHUD::pollSelectedTower() {
    std::lock_guard<std::mutex> lock(_mutex);
    if (_towerSelectionPending) {
        _towerSelectionPending = false;
        return _selectedTower;
    }
    return -1;
}

bool GameHUD::pollStartRound() {
    std::lock_guard<std::mutex> lock(_mutex);
    bool v = _startRoundPending;
    _startRoundPending = false;
    return v;
}

bool GameHUD::pollEndGame() {
    std::lock_guard<std::mutex> lock(_mutex);
    bool v = _endGamePending;
    _endGamePending = false;
    return v;
}

bool GameHUD::pollFastForward() {
    std::lock_guard<std::mutex> lock(_mutex);
    bool v = _fastForwardPending;
    _fastForwardPending = false;
    return v;
}

bool GameHUD::isFastForward() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _fastForwardActive;
}

// ============================================================
//  Asset loading
// ============================================================

void GameHUD::loadTowerButtons() {
    const std::string basePath = "assets/UI/tower_menu_buttons/";

    _towerBtns.resize(TOWER_CATALOGUE.size());

    float gridX = _sidebarX + BTN_GAP_X;
    float gridTop = _viewTop + GRID_TOP;

    for (size_t i = 0; i < TOWER_CATALOGUE.size() && i < static_cast<size_t>(MAX_TOWERS); ++i) {
        int col = static_cast<int>(i) % COLS;
        int row = static_cast<int>(i) / COLS;

        float x = gridX + col * (BTN_W + BTN_GAP_X);
        float y = gridTop + row * (BTN_H + BTN_GAP_Y);

        _towerBtns[i].init(TOWER_CATALOGUE[i], {x, y}, {BTN_W, BTN_H});
        _towerBtns[i].loadAssets(basePath);
        _towerBtns[i].setUnlocked(true);  // all towers visible from the start
    }
}

// ============================================================
//  Layout  (builds shapes & texts)
// ============================================================

void GameHUD::buildLayout() {
    // --- sidebar background ---
    _sidebarBg.setPosition({_sidebarX, _viewTop});
    _sidebarBg.setSize({_sidebarW, _windowH});
    _sidebarBg.setFillColor(sf::Color(40, 40, 50, 230));

    // --- money display ---
    float moneyY = _viewTop + 8.0f;
    _moneyBg.setPosition({_sidebarX + 8, moneyY});
    _moneyBg.setSize({_sidebarW - 16, 28});
    _moneyBg.setFillColor(sf::Color(30, 30, 30, 200));
    _moneyBg.setOutlineColor(sf::Color(200, 180, 0));
    _moneyBg.setOutlineThickness(1.0f);

    // Money icon (small sprite, left of text)
    if (_moneyIconTex.loadFromFile("assets/Misc/icon_money_dollar/1.png")) {
        _moneyIconTex.setSmooth(true);
        _moneyIcon.emplace(_moneyIconTex);
        float iconH = 20.0f;
        float iconScale = iconH / static_cast<float>(_moneyIconTex.getSize().y);
        _moneyIcon->setScale({iconScale, iconScale});
        _moneyIcon->setPosition({_sidebarX + 11.f, moneyY + 4.f});
    }

    if (_fontLoaded) {
        _moneyText.emplace(_font);
        _moneyText->setCharacterSize(16);
        _moneyText->setFillColor(sf::Color(255, 220, 0));
        // If icon loaded, offset text to the right of it
        float textOffsetX = _moneyIcon ? 30.f : 14.f;
        _moneyText->setPosition({_sidebarX + textOffsetX, moneyY + 4});
    }

    // --- lives display ---
    float livesY = _viewTop + 40.0f;
    _livesBg.setPosition({_sidebarX + 8, livesY});
    _livesBg.setSize({_sidebarW - 16, 28});
    _livesBg.setFillColor(sf::Color(30, 30, 30, 200));
    _livesBg.setOutlineColor(sf::Color(200, 40, 40));
    _livesBg.setOutlineThickness(1.0f);

    // Lives icon
    if (_livesIconTex.loadFromFile("assets/Misc/icon_hearts_lives/1.png")) {
        _livesIconTex.setSmooth(true);
        _livesIcon.emplace(_livesIconTex);
        float iconH = 20.0f;
        float iconScale = iconH / static_cast<float>(_livesIconTex.getSize().y);
        _livesIcon->setScale({iconScale, iconScale});
        _livesIcon->setPosition({_sidebarX + 11.f, livesY + 4.f});
    }

    if (_fontLoaded) {
        _livesText.emplace(_font);
        _livesText->setCharacterSize(16);
        _livesText->setFillColor(sf::Color(255, 80, 80));
        float textOffsetX = _livesIcon ? 30.f : 14.f;
        _livesText->setPosition({_sidebarX + textOffsetX, livesY + 4});
    }

    // --- tower grid area has a subtle separator ---
    // (drawn implicitly by the button sprites against the dark bg)

    // --- action buttons ---
    float btnW = _sidebarW - 20;
    float btnH = 34.0f;
    float actionsY = _viewTop + GRID_TOP + (MAX_TOWERS / COLS) * (BTN_H + BTN_GAP_Y) + 12.0f;

    // End Game
    _endGameRect = sf::FloatRect({_sidebarX + 10, actionsY}, {btnW, btnH});
    _endGameBg.setPosition({_endGameRect.position.x, _endGameRect.position.y});
    _endGameBg.setSize({_endGameRect.size.x, _endGameRect.size.y});
    _endGameBg.setFillColor(sf::Color(40, 80, 160));
    _endGameBg.setOutlineColor(sf::Color(80, 120, 200));
    _endGameBg.setOutlineThickness(1.0f);

    if (_fontLoaded) {
        _endGameLabel.emplace(_font);
        _endGameLabel->setString("End Game");
        _endGameLabel->setCharacterSize(16);
        _endGameLabel->setFillColor(sf::Color(255, 230, 0));
        sf::FloatRect lb = _endGameLabel->getLocalBounds();
        _endGameLabel->setPosition({_endGameRect.position.x + (_endGameRect.size.x - lb.size.x) / 2.0f,
                                    _endGameRect.position.y + (_endGameRect.size.y - lb.size.y) / 2.0f - 3.0f});
    }

    // Fast Forward — sprite button
    float ffY = actionsY + btnH + 8;
    _fastForwardRect = sf::FloatRect({_sidebarX + 10, ffY}, {btnW, btnH});

    static const std::string FF_BASE = "assets/UI/fast_forward_button/";
    if (_ffTexIdle.loadFromFile(FF_BASE + "1.png") && _ffTexHover.loadFromFile(FF_BASE + "2.png") &&
        _ffTexActive.loadFromFile(FF_BASE + "3.png")) {
        _ffSprite.emplace(_ffTexIdle);
        // Scale proportionally to fit within the button rect (fit-by-height, centre horizontally)
        sf::Vector2u ts = _ffTexIdle.getSize();
        float scale = _fastForwardRect.size.y / static_cast<float>(ts.y);
        float scaledW = ts.x * scale;
        float offsetX = (_fastForwardRect.size.x - scaledW) / 2.0f;
        _ffSprite->setScale({scale, scale});
        _ffSprite->setPosition({_fastForwardRect.position.x + offsetX, _fastForwardRect.position.y});
    }

    // Start Round
    float startY = ffY + btnH + 8;
    float startH = 48.0f;
    _startRoundRect = sf::FloatRect({_sidebarX + 10, startY}, {btnW, startH});
    _startRoundBg.setPosition({_startRoundRect.position.x, _startRoundRect.position.y});
    _startRoundBg.setSize({_startRoundRect.size.x, _startRoundRect.size.y});
    _startRoundBg.setFillColor(sf::Color(0, 150, 30));
    _startRoundBg.setOutlineColor(sf::Color(0, 200, 50));
    _startRoundBg.setOutlineThickness(2.0f);

    if (_fontLoaded) {
        _startRoundLabel.emplace(_font);
        _startRoundLabel->setString("START\nROUND!");
        _startRoundLabel->setCharacterSize(16);
        _startRoundLabel->setFillColor(sf::Color(255, 230, 0));
        sf::FloatRect lb = _startRoundLabel->getLocalBounds();
        _startRoundLabel->setPosition(
            {_startRoundRect.position.x + (_startRoundRect.size.x - lb.size.x) / 2.0f,
             _startRoundRect.position.y + (_startRoundRect.size.y - lb.size.y) / 2.0f - 4.0f});
    }

    // Save Game button (below Start Round, above bottom bar)
    float saveH = 28.0f;
    float saveY = startY + startH + 4;
    _saveGameRect = sf::FloatRect({_sidebarX + 10, saveY}, {btnW, saveH});
    _saveGameBg.setPosition({_saveGameRect.position.x, _saveGameRect.position.y});
    _saveGameBg.setSize({_saveGameRect.size.x, _saveGameRect.size.y});
    _saveGameBg.setFillColor(sf::Color(40, 80, 120));
    _saveGameBg.setOutlineColor(sf::Color(60, 120, 180));
    _saveGameBg.setOutlineThickness(1.0f);

    if (_fontLoaded) {
        _saveGameLabel.emplace(_font);
        _saveGameLabel->setString("Save Game");
        _saveGameLabel->setCharacterSize(14);
        _saveGameLabel->setFillColor(sf::Color(200, 230, 255));
        sf::FloatRect lb = _saveGameLabel->getLocalBounds();
        _saveGameLabel->setPosition({_saveGameRect.position.x + (_saveGameRect.size.x - lb.size.x) / 2.0f,
                                     _saveGameRect.position.y + (_saveGameRect.size.y - lb.size.y) / 2.0f - 2.0f});
    }

    // --- bottom bar ---
    float barH = 32.0f;
    float barY = _viewTop + _windowH - barH;
    _bottomBar.setPosition({0, barY});
    _bottomBar.setSize({_sidebarX + _sidebarW, barH});
    _bottomBar.setFillColor(sf::Color(20, 20, 20, 220));

    if (_fontLoaded) {
        // All meta info lives in the single bottom bar line
        _bottomBarText.emplace(_font);
        _bottomBarText->setCharacterSize(14);
        _bottomBarText->setFillColor(sf::Color(200, 200, 200));
        _bottomBarText->setPosition({10, barY + 7});

        // Message text also in the bar, right side
        _messageText.emplace(_font);
        _messageText->setCharacterSize(13);
        _messageText->setFillColor(sf::Color(255, 255, 180));
        _messageText->setPosition({10, barY + 7});
    }
}

// ============================================================
//  UI thread
// ============================================================

void GameHUD::uiThreadLoop() {
    while (_running.load()) {
        processInput();
        // ~60 Hz UI update rate
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}

void GameHUD::processInput() {
    std::lock_guard<std::mutex> lock(_mutex);

    // ---- update tower button hover states ----
    _hoveredTower = -1;
    for (size_t i = 0; i < _towerBtns.size(); ++i) {
        bool hovering = _towerBtns[i].contains(_mousePos);
        if (hovering) {
            _hoveredTower = static_cast<int>(i);
            bool affordable = (_money >= _towerBtns[i].getInfo().cost);
            if (_mouseDown) {
                _towerBtns[i].setState(TowerButton::BtnState::Pressed);
            } else {
                _towerBtns[i].setState(affordable ? TowerButton::BtnState::Hovered : TowerButton::BtnState::Disabled);
            }
        } else {
            bool affordable = (_money >= _towerBtns[i].getInfo().cost);
            _towerBtns[i].setState(affordable ? TowerButton::BtnState::Normal : TowerButton::BtnState::Disabled);
        }
    }

    // ---- update action button hover states ----
    _startRoundHovered = _startRoundRect.contains(_mousePos);
    _endGameHovered = _endGameRect.contains(_mousePos);
    _fastForwardHovered = _fastForwardRect.contains(_mousePos);
    _saveGameHovered = _saveGameRect.contains(_mousePos);

    // ---- process pending click ----
    if (_clickPending) {
        _clickPending = false;

        // Check tower buttons
        for (size_t i = 0; i < _towerBtns.size(); ++i) {
            if (_towerBtns[i].contains(_clickPos)) {
                if (_money >= _towerBtns[i].getInfo().cost) {
                    _selectedTower = static_cast<int>(i);
                    _towerSelectionPending = true;
                }
                break;
            }
        }

        // Check action buttons
        if (_startRoundRect.contains(_clickPos)) {
            _startRoundPending = true;
        }
        if (_endGameRect.contains(_clickPos)) {
            _endGamePending = true;
        }
        if (_fastForwardRect.contains(_clickPos)) {
            _fastForwardActive = !_fastForwardActive;
            _fastForwardPending = true;
        }
        if (_saveGameRect.contains(_clickPos) && !_roundActive) {
            _saveGamePending = true;
        }
    }
}

bool GameHUD::pollSaveGame() {
    std::lock_guard<std::mutex> lock(_mutex);
    bool v = _saveGamePending;
    _saveGamePending = false;
    return v;
}

// ============================================================
//  Drawing  (called from render thread)
// ============================================================

void GameHUD::draw(sf::RenderWindow& window) {
    std::lock_guard<std::mutex> lock(_mutex);

    // --- sidebar background ---
    window.draw(_sidebarBg);

    // --- money ---
    window.draw(_moneyBg);
    if (_moneyIcon)
        window.draw(*_moneyIcon);
    if (_fontLoaded && _moneyText) {
        _moneyText->setString(std::to_string(_money));
        window.draw(*_moneyText);
    }

    // --- lives ---
    window.draw(_livesBg);
    if (_livesIcon)
        window.draw(*_livesIcon);
    if (_fontLoaded && _livesText) {
        _livesText->setString(std::to_string(_lives));
        window.draw(*_livesText);
    }

    // --- tower buttons ---
    for (auto& btn : _towerBtns) {
        btn.draw(window);
    }

    // --- hovered tower tooltip ---
    if (_hoveredTower >= 0 && _hoveredTower < static_cast<int>(_towerBtns.size()) && _fontLoaded) {
        const TowerInfo& info = _towerBtns[_hoveredTower].getInfo();
        sf::Text tooltip(_font);
        tooltip.setString(info.name + " ($" + std::to_string(info.cost) + ")");
        tooltip.setCharacterSize(13);

        bool affordable = (_money >= info.cost);
        tooltip.setFillColor(affordable ? sf::Color(200, 255, 200) : sf::Color(255, 150, 150));

        // Position below the tower grid
        float tooltipY = _viewTop + GRID_TOP + (MAX_TOWERS / COLS) * (BTN_H + BTN_GAP_Y) - 6.0f;
        sf::FloatRect lb = tooltip.getLocalBounds();
        tooltip.setPosition({_sidebarX + (_sidebarW - lb.size.x) / 2.0f, tooltipY});
        window.draw(tooltip);
    }

    // --- action buttons ---
    // End Game
    {
        sf::Color col = _endGameHovered ? sf::Color(60, 110, 200) : sf::Color(40, 80, 160);
        _endGameBg.setFillColor(col);
        window.draw(_endGameBg);
        if (_fontLoaded && _endGameLabel)
            window.draw(*_endGameLabel);
    }

    // Fast Forward
    if (_ffSprite) {
        const sf::Texture& tex = _fastForwardActive ? _ffTexActive : (_fastForwardHovered ? _ffTexHover : _ffTexIdle);
        _ffSprite->setTexture(tex);
        window.draw(*_ffSprite);
    }

    // Start Round — orange while a round is running, green otherwise
    {
        sf::Color col;
        if (_roundActive) {
            col = _startRoundHovered ? sf::Color(220, 120, 0) : sf::Color(190, 95, 0);
        } else {
            col = _startRoundHovered ? sf::Color(0, 180, 40) : sf::Color(0, 150, 30);
        }
        _startRoundBg.setFillColor(col);
        _startRoundBg.setOutlineColor(_roundActive ? sf::Color(255, 160, 0) : sf::Color(0, 200, 50));
        window.draw(_startRoundBg);
        if (_fontLoaded && _startRoundLabel)
            window.draw(*_startRoundLabel);
    }

    // Save Game
    {
        sf::Color col = _roundActive ? sf::Color(40, 40, 60)
                                     : (_saveGameHovered ? sf::Color(60, 110, 170) : sf::Color(40, 80, 120));
        _saveGameBg.setFillColor(col);
        _saveGameBg.setOutlineColor(_roundActive ? sf::Color(60, 60, 80) : sf::Color(60, 120, 180));
        window.draw(_saveGameBg);
        if (_fontLoaded && _saveGameLabel) {
            _saveGameLabel->setFillColor(_roundActive ? sf::Color(100, 100, 120) : sf::Color(200, 230, 255));
            window.draw(*_saveGameLabel);
        }
    }

    // --- bottom bar — always on top so it never gets covered ---
    window.draw(_bottomBar);
    if (_fontLoaded) {
        // Left side: Round X/Y  |  EASY
        if (_bottomBarText) {
            std::string modeLabel = _difficulty + (_sandboxMode ? "/SANDBOX" : "");
            std::string meta =
                "Round " + std::to_string(_curRound) + " / " + std::to_string(_totalRounds) + "   |   " + modeLabel;
            _bottomBarText->setString(meta);
            _bottomBarText->setFillColor(sf::Color(180, 220, 180));
            window.draw(*_bottomBarText);
        }

        // Right side: status message (right-aligned)
        if (!_message.empty() && _messageText) {
            _messageText->setString(_message);
            sf::FloatRect lb = _messageText->getLocalBounds();
            _messageText->setPosition({_sidebarX - lb.size.x - 12.0f, _messageText->getPosition().y});
            window.draw(*_messageText);
        }
    }
}
