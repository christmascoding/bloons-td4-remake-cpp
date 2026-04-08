#include "BananaFarm.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <iostream>

// ============================================================
//  Upgrade metadata
// ============================================================

std::string BananaFarm::getUpgradeName(int tier) const {
    switch (tier) {
        case 1: return "More Bananas";
        case 2: return "Banana Plantation";
        case 3: return "Banana Republic";
        case 4: return "Banana Research Facility";
        default: return "";
    }
}

int BananaFarm::getUpgradeCost(int tier) const {
    auto& cfg = GameConfig::instance();
    switch (tier) {
        case 1: return cfg.scaledCost(cfg.getInt("towers.banana_farm.upgrade_1.cost",   340));
        case 2: return cfg.scaledCost(cfg.getInt("towers.banana_farm.upgrade_2.cost",  1020));
        case 3: return cfg.scaledCost(cfg.getInt("towers.banana_farm.upgrade_3.cost",  2125));
        case 4: return cfg.scaledCost(cfg.getInt("towers.banana_farm.upgrade_4.cost",  8500));
        default: return 0;
    }
}

std::string BananaFarm::getUpgradeDescription(int tier) const {
    switch (tier) {
        case 1: return "Increases money generated to $120 per round.";
        case 2: return "Banana plantation generates $250 money per round.";
        case 3: return "Banana republic pulls in a cool $500 money per round.";
        case 4: return "High tech facility earns a staggering $2000 per round.";
        default: return "";
    }
}

void BananaFarm::applyUpgrade(int newLevel) {
    _upgradeLevel.store(newLevel);
}

// ============================================================
//  Asset loading
// ============================================================

void BananaFarm::loadAssets() {
    std::cerr << "[BananaFarm] loadAssets() START this=" << this << "\n" << std::flush;
    Tower::loadAssets();
    std::cerr << "[BananaFarm] Tower::loadAssets() done, _extraAssetsLoaded=" << _extraAssetsLoaded << "\n" << std::flush;
    if (_extraAssetsLoaded) return;

    auto loadTex = [](sf::Texture& tex, const std::string& path) {
        std::cerr << "[BananaFarm] loading: " << path << "\n" << std::flush;
        if (!tex.loadFromFile(path))
            std::cerr << "BananaFarm: failed to load: " << path << "\n";
        else
            tex.setSmooth(true);
        std::cerr << "[BananaFarm] loaded: " << path << " size=" << tex.getSize().x << "x" << tex.getSize().y << "\n" << std::flush;
    };

    loadTex(_arrowOneTex, "assets/Misc/tower_upgrades_arrows_one/1.png");
    loadTex(_tripleTex,   "assets/Misc/towers_bananafarm_triple/1.png");
    loadTex(_cityTex,     "assets/Misc/towers_bananafarm_city/1.png");
    loadTex(_factoryTex,  "assets/Misc/towers_bananafarm_factory/1.png");
    _extraAssetsLoaded = true;
    std::cerr << "[BananaFarm] loadAssets() DONE this=" << this << "\n" << std::flush;
}

// ============================================================
//  Rendering (static building — no rotation)
// ============================================================

void BananaFarm::draw(sf::RenderWindow& window) const {
    if (!_assetsLoaded || !_extraAssetsLoaded) return;

    sf::Vector2f pos;
    int level;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        pos   = _position;
        level = _upgradeLevel.load();
    }

    float displayScale = GameConfig::instance().getFloat("display.scale_factor", 1.0f);
    float desiredH     = getDrawSize() * displayScale;

    auto drawTex = [&](const sf::Texture& tex) {
        if (tex.getSize().x == 0) return;
        sf::Sprite spr(tex);
        sf::Vector2u sz = tex.getSize();
        spr.setOrigin({sz.x / 2.f, sz.y / 2.f});
        spr.setPosition(pos);
        spr.setScale({desiredH / sz.y, desiredH / sz.y});
        window.draw(spr);
    };

    if (level >= 4 && _factoryTex.getSize().x > 0) { drawTex(_factoryTex); return; }
    if (level >= 3 && _cityTex.getSize().x > 0)    { drawTex(_cityTex);    return; }
    if (level >= 2 && _tripleTex.getSize().x > 0)  { drawTex(_tripleTex);  return; }

    // Tiers 0-1: base sprite (+ arrow overlay for tier 1)
    if (_placeFrames.empty()) return;
    drawTex(_placeFrames[0]);

    if (level == 1 && _arrowOneTex.getSize().x > 0) {
        sf::Sprite arrow(_arrowOneTex);
        sf::Vector2u asz = _arrowOneTex.getSize();
        arrow.setScale({10.f / asz.y, 10.f / asz.y});
        arrow.setPosition({pos.x + desiredH * 0.30f, pos.y - desiredH * 0.50f});
        window.draw(arrow);
    }
}

// ============================================================
//  Attack loop — idle (no attacks)
// ============================================================

void BananaFarm::attackLoop() {
    std::cerr << "[BananaFarm] attackLoop() START this=" << this << "\n" << std::flush;
    while (!_stopRequested.load() && _active.load()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    std::cerr << "[BananaFarm] attackLoop() END this=" << this << "\n" << std::flush;
}
