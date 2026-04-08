#include "DifficultySelectorState.hpp"
#include "MapSelectorState.hpp"
#include "AssetManager.hpp"
#include "GameConfig.hpp"
#include "UIConstants.hpp"
#include <iostream>

DifficultySelectorState::DifficultySelectorState(GameDataRef data) : _data(data) {}

void DifficultySelectorState::init() {
    _data->window.setView(_data->getScaledView());
    buildLayout();
}

void DifficultySelectorState::resume() {
    _data->window.setView(_data->getScaledView());
    _skipClick = true;
    buildLayout();
}

// ============================================================
//  Layout
// ============================================================

void DifficultySelectorState::buildLayout() {
    _built = false;
    _backButton.reset();

    sf::FloatRect vis = _data->getVisibleRect();
    try {
        _backButton = std::make_unique<Button>(sf::Vector2f(vis.position.x + UI::MARGIN, vis.position.y + UI::MARGIN),
                                               sf::Vector2f(UI::COMPACT_BTN_W, UI::COMPACT_BTN_H), "Back",
                                               AssetManager::getFont("default"));
        _backButton->setIdleColor(sf::Color(100, 100, 100));
        _backButton->setHoverColor(sf::Color(150, 150, 150));
        _backButton->setPressColor(sf::Color(50, 50, 50));
    } catch (...) {
    }

    // --- Difficulty options ---
    struct OptionDef {
        Difficulty diff;
        float mult;
        std::string label;
        std::string desc;
        std::string iconPath;
    };
    const std::array<OptionDef, 3> defs{{
        {Difficulty::Beginner, 1.00f, "Beginner", "Easy - lower costs", "assets/Misc/difficultyIcon_Beginner/1.png"},
        {Difficulty::Intermediate, 1.18f, "Intermediate", "Medium - standard costs",
         "assets/Misc/difficultyIcon_Intermediate/1.png"},
        {Difficulty::Advanced, 1.27f, "Advanced", "Hard - higher costs", "assets/Misc/difficultyIcon_Advanced/1.png"},
    }};

    for (size_t i = 0; i < 3; ++i) {
        _options[i].difficulty = defs[i].diff;
        _options[i].costMultiplier = defs[i].mult;
        _options[i].label = defs[i].label;
        _options[i].desc = defs[i].desc;
        if (!_options[i].iconTex.loadFromFile(defs[i].iconPath)) {
            std::cerr << "DifficultySelectorState: failed to load icon: " << defs[i].iconPath << std::endl;
        }
        _options[i].iconTex.setSmooth(true);
        _options[i].hovered = false;
    }

    // --- Title ---
    try {
        sf::Text t(AssetManager::getFont("default"), "Select Difficulty", 52);
        t.setFillColor(sf::Color::White);
        sf::FloatRect lb = t.getLocalBounds();
        t.setPosition({vis.position.x + (vis.size.x - lb.size.x) / 2.f, vis.position.y + 40.f});
        _title = t;
    } catch (...) {
    }

    // --- Card hit rects: three equally-spaced cards ---
    const float cardW = 220.f;
    const float cardH = 280.f;
    const float gap = 40.f;
    const float totalW = 3.f * cardW + 2.f * gap;
    const float startX = vis.position.x + (vis.size.x - totalW) / 2.f;
    const float cardY = vis.position.y + 130.f;

    for (int i = 0; i < 3; ++i) {
        _options[i].hitRect = sf::FloatRect({startX + i * (cardW + gap), cardY}, {cardW, cardH});
    }

    _built = true;
}

// ============================================================
//  Input
// ============================================================

void DifficultySelectorState::handleInput() {
    _mousePos = _data->window.mapPixelToCoords(sf::Mouse::getPosition(_data->window));

    for (auto& opt : _options) {
        opt.hovered = opt.hitRect.contains(_mousePos);
    }
    if (_backButton) {
        _backButton->update(_mousePos);
        _backButton->resetClicked();
    }

    while (const auto event = _data->window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _data->window.close();
            return;
        }
        if (event->getIf<sf::Event::Resized>()) {
            _data->window.setView(_data->getScaledView());
            buildLayout();
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>();
            keyPressed && keyPressed->code == sf::Keyboard::Key::Escape) {
            _data->machine.removeState();
            return;
        }
        if (_skipClick) {
            if (const auto* rel = event->getIf<sf::Event::MouseButtonReleased>();
                rel && rel->button == sf::Mouse::Button::Left)
                _skipClick = false;
            continue;
        }
        if (const auto* mp = event->getIf<sf::Event::MouseButtonPressed>();
            mp && mp->button == sf::Mouse::Button::Left) {
            sf::Vector2f click = _data->window.mapPixelToCoords({mp->position.x, mp->position.y});

            if (_backButton && _backButton->getGlobalBounds().contains(click)) {
                _data->machine.removeState();
                return;
            }

            for (auto& opt : _options) {
                if (opt.hitRect.contains(click)) {
                    // Apply difficulty
                    _data->settings.difficulty = opt.difficulty;
                    GameConfig::instance().setDifficultyMultiplier(opt.costMultiplier);
                    _data->machine.addState(std::make_unique<MapSelectorState>(_data), false);
                    return;
                }
            }
        }
    }
}

// ============================================================
//  Draw
// ============================================================

void DifficultySelectorState::draw(float /*dt*/) {
    _data->window.clear(sf::Color(20, 20, 30));

    if (_title)
        _data->window.draw(*_title);
    if (_backButton)
        _backButton->draw(_data->window);

    if (!_built)
        return;

    try {
        const sf::Font& font = AssetManager::getFont("default");

        for (const auto& opt : _options) {
            sf::FloatRect r = opt.hitRect;

            // Card background
            sf::RectangleShape card({r.size.x, r.size.y});
            card.setPosition(r.position);
            card.setFillColor(opt.hovered ? sf::Color(50, 80, 130, 220) : sf::Color(30, 50, 90, 200));
            card.setOutlineColor(opt.hovered ? sf::Color(120, 180, 255) : sf::Color(70, 100, 160));
            card.setOutlineThickness(2.f);
            _data->window.draw(card);

            // Icon image (centred in upper portion of card)
            if (opt.iconTex.getSize().x > 0) {
                const float iconMaxH = 140.f;
                sf::Vector2u ts = opt.iconTex.getSize();
                float scale = iconMaxH / static_cast<float>(ts.y);
                float scaledW = ts.x * scale;

                sf::Sprite spr(opt.iconTex);
                spr.setScale({scale, scale});
                spr.setPosition({r.position.x + (r.size.x - scaledW) / 2.f, r.position.y + 14.f});
                _data->window.draw(spr);
            }

            // Label (bold, centred)
            {
                sf::Text lbl(font, opt.label, 22);
                lbl.setFillColor(sf::Color::White);
                lbl.setStyle(sf::Text::Bold);
                sf::FloatRect lb = lbl.getLocalBounds();
                lbl.setPosition({r.position.x + (r.size.x - lb.size.x) / 2.f, r.position.y + 165.f});
                _data->window.draw(lbl);
            }

            // Description line
            {
                sf::Text desc(font, opt.desc, 14);
                desc.setFillColor(sf::Color(180, 200, 220));
                sf::FloatRect lb = desc.getLocalBounds();
                desc.setPosition({r.position.x + (r.size.x - lb.size.x) / 2.f, r.position.y + 196.f});
                _data->window.draw(desc);
            }

            // Cost tag
            {
                std::string costStr = (opt.costMultiplier == 1.0f)
                                          ? "1.0x costs"
                                          : (opt.costMultiplier < 1.2f ? "1.18x costs" : "1.27x costs");
                sf::Text cost(font, costStr, 13);
                cost.setFillColor(opt.hovered ? sf::Color(255, 220, 80) : sf::Color(160, 160, 160));
                sf::FloatRect lb = cost.getLocalBounds();
                cost.setPosition({r.position.x + (r.size.x - lb.size.x) / 2.f, r.position.y + 220.f});
                _data->window.draw(cost);
            }
        }
    } catch (...) {
    }
}
