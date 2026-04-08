#include "GameState.hpp"
#include "GameOverState.hpp"
#include "ConfirmExitState.hpp"
#include "Game.hpp"
#include "AssetManager.hpp"
#include <iostream>

GameState::GameState(GameDataRef data, int mapId, std::optional<GameSave> pendingSave)
    : _data(data)
    , _mapId(mapId)
    , _pendingSave(std::move(pendingSave)) {}

GameState::~GameState() {
    _hud.stopUIThread();
    _towerManager.clear();
    _projectileManager.clear();
}

void GameState::init() {
    // Set initial view with proper scaling
    _data->window.setView(_data->getScaledView());

    // Read starting values from config
    auto& cfg = GameConfig::instance();
    _money = cfg.getInt("game.starting_money", 650);
    _lives = cfg.getInt("game.starting_lives", 200);
    const int baseRounds = cfg.getInt("game.total_rounds", 50);
    switch (_data->settings.difficulty) {
        case Difficulty::Intermediate:
            _totalRounds = cfg.getInt("game.total_rounds_intermediate", 60);
            break;
        case Difficulty::Advanced:
            _totalRounds = cfg.getInt("game.total_rounds_advanced", 75);
            break;
        case Difficulty::Beginner:
        default:
            _totalRounds = cfg.getInt("game.total_rounds_beginner", baseRounds);
            break;
    }
    _currentRound = 0;

    _map = std::make_unique<Map>(_mapId);
    _map->load();

    // Fit the map into the left portion of the visible area, preserving aspect ratio.
    // Reserve space on the right for the UI sidebar.
    sf::FloatRect vis = _data->getVisibleRect();
    float sidebarWidth = 200.0f;
    float availW = vis.size.x - sidebarWidth;
    float availH = vis.size.y;

    sf::Vector2u mapImgSize = _map->getMapSize();
    if (mapImgSize.x == 0 || mapImgSize.y == 0) {
        mapImgSize = {640, 640};  // fallback
    }

    float scale = std::min(availW / mapImgSize.x, availH / mapImgSize.y);
    float mapW = mapImgSize.x * scale;
    float mapH = mapImgSize.y * scale;
    float offsetX = vis.position.x + (availW - mapW) / 2.0f;
    float offsetY = vis.position.y + (availH - mapH) / 2.0f;

    _map->setDisplayRect(sf::FloatRect({offsetX, offsetY}, {mapW, mapH}));

    // --- Set up bloon manager ---
    _bloonManager.loadAssets();
    auto scaledWP = _map->getScaledWaypoints();
    _bloonManager.setPath(scaledWP, scale);

    std::cout << "GameState initialised – map " << _mapId << " displayed at (" << offsetX << ", " << offsetY
              << ") size " << mapW << "x" << mapH << std::endl;

    // --- Initialise the sidebar HUD (runs its own UI thread) ---
    float sidebarX = vis.position.x + vis.size.x - sidebarWidth;
    _hud.init(sidebarX, sidebarWidth, vis.size.y, vis.position.y);
    _hud.setMoney(_money);
    _hud.setLives(_lives);
    _hud.setRound(_currentRound, _totalRounds);
    {
        float mult = GameConfig::instance().getDifficultyMultiplier();
        std::string diffLabel;
        if      (mult > 1.19f) diffLabel = "ADVANCED";
        else if (mult > 1.01f) diffLabel = "INTERMEDIATE";
        else                   diffLabel = "EASY";
        _hud.setDifficulty(diffLabel);
    }
    _hud.startUIThread();

    // --- Initialise the upgrade HUD (sits above the bottom info bar) ---
    // The GameHUD draws a 32px info bar at the very bottom of the view.
    // Position the upgrade HUD just above it so the bar stays visible.
    {
        sf::Font font = AssetManager::getFont("default");
        const float upgradeH = 150.0f;
        const float bottomBarH = 32.0f;
        _upgradeHUD.init(vis.position.x, vis.position.y + vis.size.y - upgradeH - bottomBarH, vis.size.x - sidebarWidth,
                         upgradeH, font);
    }

    // --- Connect tower system to bloons & projectiles ---
    _towerManager.setBloonManager(&_bloonManager);
    _towerManager.setProjectileManager(&_projectileManager);
    _towerManager.setPathWaypoints(scaledWP);

    if (_pendingSave.has_value()) {
        loadFromSave(*_pendingSave);
        _pendingSave.reset();
    }
}

void GameState::handleInput() {
    // SFML input functions must only be called from the thread that owns the
    // window (main thread), otherwise X11 state gets corrupted on Linux.
    // Store mouse position for use in update() and draw().
    _mousePos = _data->window.mapPixelToCoords(sf::Mouse::getPosition(_data->window));

    // Feed current mouse position to HUD every frame
    _hud.feedMousePosition(_mousePos);
    _upgradeHUD.feedMousePosition(_mousePos);

    while (const std::optional<sf::Event> event = _data->window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            // Clean up immediately before showing dialog, we'll restore if user cancels
            _upgradeHUD.hide();
            _selectedTower = nullptr;
            _data->machine.addState(std::make_unique<ConfirmExitState>(_data, ExitAction::CloseWindow), false);
            return;
        }
        if (event->getIf<sf::Event::Resized>()) {
            _data->window.setView(_data->getScaledView());
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::Escape) {
                if (_aimingMortar) {
                    _aimingMortar = false;
                    _mortarToAim = nullptr;
                    _hud.setMessage("Mortar aiming cancelled");
                } else if (_placingTower) {
                    _placingTower = false;
                    _placingTowerIndex = -1;
                    _placementGhost.reset();
                    _hud.setMessage("Placement cancelled");
                    std::cout << "Tower placement cancelled" << std::endl;
                } else {
                    _upgradeHUD.hide();
                    _selectedTower = nullptr;
                    _exitingToMap = true;  // Signal that we're exiting
                    _data->machine.addState(std::make_unique<ConfirmExitState>(_data, ExitAction::ReturnToMap), false);
                    return;
                }
            }
        }
        // Right-click cancels placement/aiming mode or closes upgrade HUD
        if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>();
            mousePressed && mousePressed->button == sf::Mouse::Button::Right) {
            if (_aimingMortar) {
                _aimingMortar = false;
                _mortarToAim = nullptr;
                _hud.setMessage("Mortar aiming cancelled");
            } else if (_placingTower) {
                _placingTower = false;
                _placingTowerIndex = -1;
                _placementGhost.reset();
                _hud.setMessage("Placement cancelled");
                std::cout << "Tower placement cancelled (right-click)" << std::endl;
            } else if (_upgradeHUD.isVisible()) {
                _upgradeHUD.hide();
                _selectedTower = nullptr;
            }
        }
        if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>();
            mousePressed && mousePressed->button == sf::Mouse::Button::Left) {
            sf::Vector2f click = _data->window.mapPixelToCoords({mousePressed->position.x, mousePressed->position.y});

            // Win dialog takes priority
            if (_showWinDialog) {
                sf::FloatRect vis = _data->getVisibleRect();
                const float dw = 380.f, dh = 200.f;
                float dlgX = vis.position.x + (vis.size.x - dw) / 2.f;
                float dlgY = vis.position.y + (vis.size.y - dh) / 2.f;
                sf::FloatRect contRect({dlgX + 30.f, dlgY + 120.f}, {150.f, 40.f});
                sf::FloatRect exitRect({dlgX + dw - 180.f, dlgY + 120.f}, {150.f, 40.f});
                if (contRect.contains(click)) {
                    _showWinDialog = false;
                    _sandboxMode = true;
                    _hud.setSandboxMode(true);
                    _hud.setMessage("Sandbox mode: unlimited rounds!");
                } else if (exitRect.contains(click)) {
                    _showWinDialog = false;
                    _hud.stopUIThread();
                    _bloonManager.clear();
                    _towerManager.clear();
                    _projectileManager.clear();
                    GameConfig::instance().setSpeedMultiplier(1.0f);
                    _data->machine.removeState();
                    return;
                }
                return;  // don't process other clicks while dialog is open
            }

            sf::FloatRect vis = _data->getVisibleRect();
            float sidebarEdge = vis.position.x + vis.size.x - 200.0f;

            if (_placingTower && click.x < sidebarEdge) {
                // ---- Try to place the tower on the map ----
                bool onLand = _map->isLand(click.x, click.y);
                bool onWater = _map->isWater(click.x, click.y);
                bool hasSpace = _towerManager.hasSpaceAt(click);
                bool canPlace = (_placementGhost->requiresLand() ? onLand : true) &&
                                (_placementGhost->requiresWater() ? onWater : true) && hasSpace;

                if (canPlace) {
                    int cost = _placementGhost->getCost();
                    if (_money >= cost) {
                        _money -= cost;
                        _towerManager.placeTower(std::move(_placementGhost), click, *_map);
                        _placingTower = false;
                        _placingTowerIndex = -1;
                        _hud.setMoney(_money);
                        _hud.setMessage("Tower placed!");
                        std::cout << "Tower placed! Money remaining: " << _money << std::endl;
                    } else {
                        _hud.setMessage("Not enough money!");
                        std::cout << "Cannot place: not enough money" << std::endl;
                    }
                } else {
                    _hud.setMessage(hasSpace ? "Can't place here!" : "Too close to another tower!");
                    std::cout << "Cannot place tower at this position" << std::endl;
                }
            } else if (_aimingMortar && click.x < sidebarEdge) {
                // ---- Confirm mortar target ----
                _mortarToAim->setTargetPos(click);
                _aimingMortar = false;
                _mortarToAim = nullptr;
                _hud.setMessage("Mortar target set!");
            } else if (click.x >= sidebarEdge) {
                // Click on sidebar → feed to sidebar HUD
                _hud.feedClick(click);
            } else if (_upgradeHUD.isVisible() && _upgradeHUD.getRect().contains(click)) {
                // Click on upgrade HUD panel → feed to upgrade HUD
                _upgradeHUD.feedClick(click);
            } else {
                // Click on map area → check for tower selection
                Tower* hit = _towerManager.getTowerAt(click, 30.0f);
                if (hit) {
                    _selectedTower = hit;
                    _upgradeHUD.show(hit, _money);
                } else {
                    _selectedTower = nullptr;
                    _upgradeHUD.hide();
                }
            }
        }
        if (const auto* mouseReleased = event->getIf<sf::Event::MouseButtonReleased>();
            mouseReleased && mouseReleased->button == sf::Mouse::Button::Left) {
            _hud.feedRelease();
        }
    }

    // Save dialog must run on the render (main) thread — Windows COM file dialogs
    // require an STA thread with a message pump.  The HUD sets a pending flag on
    // click; we consume it here (main thread) rather than in update() (logic thread).
    if (_hud.pollSaveGame() && !_waveStarted)
        saveGame();
}

void GameState::update(float dt) {
    // Note: _mousePos is updated in handleInput() from the main thread.
    // Do NOT call sf::Mouse::getPosition() here – it runs in the logic thread
    // and would corrupt X11 event state on Linux.

    _bloonManager.update(dt);
    _projectileManager.update();
    _towerManager.feedMousePosition(_mousePos);
    _towerManager.applyBeaconEffects();

    // Collect gold from popped bloons
    int reward = _bloonManager.popReward();
    if (reward > 0) {
        _money += reward;
        _hud.setMoney(_money);
    }

    // Allow starting another wave once the current one is fully done
    if (_waveStarted && _bloonManager.activeCount() == 0) {
        _waveStarted = false;
        _towerManager.setRoundActive(false);  // stop spike production between rounds
        _hud.setRoundActive(false);

        // Collect Banana Farm income
        int farmIncome = _towerManager.collectBananaIncome();
        if (farmIncome > 0) {
            _money += farmIncome;
            _hud.setMoney(_money);
            _hud.setMessage("Round complete! Banana Farms: +$" + std::to_string(farmIncome));
        }

        // Win condition: all rounds cleared
        if (_currentRound >= _totalRounds && !_sandboxMode) {
            _showWinDialog = true;
            _hud.setMessage("You Win!");
        }
    }

    // --- Poll HUD events ---
    int towerIdx = _hud.pollSelectedTower();
    if (towerIdx >= 0) {
        // Create a ghost tower for placement preview
        auto ghost = TowerManager::createTower(towerIdx);
        if (ghost) {
            int cost = ghost->getCost();
            if (_money >= cost) {
                ghost->loadAssets();
                _placementGhost = std::move(ghost);
                _placingTower = true;
                _placingTowerIndex = towerIdx;
                _hud.setMessage("Click to place " + _placementGhost->getName() + " ($" + std::to_string(cost) + ")");
                std::cout << "Entering placement mode for tower index " << towerIdx << std::endl;
            } else {
                _hud.setMessage("Not enough money! Need $" + std::to_string(cost));
                std::cout << "Can't afford tower index " << towerIdx << std::endl;
            }
        } else {
            _hud.setMessage("Tower not yet implemented!");
            std::cout << "Tower index " << towerIdx << " not implemented yet" << std::endl;
        }
    }

    if (_hud.pollStartRound() && !_waveStarted) {
        ++_currentRound;
        _projectileManager.clearRoadSpikes();  // remove leftover spikes
        _bloonManager.startWaveForRound(_currentRound);
        _towerManager.setRoundActive(true);  // enable spike production
        _hud.setRoundActive(true);
        _waveStarted = true;
        _hud.setRound(_currentRound, _totalRounds);
        _hud.setMessage("Round " + std::to_string(_currentRound) + " started!");
        std::cout << "Wave started via HUD!" << std::endl;
    }

    if (_hud.pollFastForward()) {
        auto& cfg = GameConfig::instance();
        float ff = cfg.getFloat("game.fast_forward_multiplier", 3.0f);
        bool active = _hud.isFastForward();
        cfg.setSpeedMultiplier(active ? ff : 1.0f);
        _hud.setMessage(active ? "Fast forward ON (" + std::to_string((int)ff) + "x)" : "Normal speed");
        std::cout << "Speed multiplier: " << (active ? ff : 1.0f) << std::endl;
    }

    if (_hud.pollEndGame()) {
        std::cout << "End Game clicked" << std::endl;
        _hud.stopUIThread();
        _bloonManager.clear();
        _towerManager.clear();
        _projectileManager.clear();
        _data->machine.removeState();
        return;
    }

    // --- Poll Upgrade HUD events ---
    if (_upgradeHUD.isVisible() && _selectedTower) {
        _upgradeHUD.setMoney(_money);

        if (_upgradeHUD.pollUpgradePurchased()) {
            int curLevel = _selectedTower->getUpgradeLevel();
            int maxLevel = _selectedTower->getMaxUpgrades();
            if (curLevel < maxLevel) {
                int nextLevel = curLevel + 1;
                int cost = _selectedTower->getUpgradeCost(nextLevel);
                if (_money >= cost) {
                    _money -= cost;
                    _selectedTower->addSpent(cost);
                    _selectedTower->applyUpgrade(nextLevel);
                    _hud.setMoney(_money);
                    _hud.setMessage("Upgraded: " + _selectedTower->getUpgradeName(nextLevel) + "!");
                } else {
                    _hud.setMessage("Not enough money for this upgrade!");
                }
            }
        }

        if (_upgradeHUD.pollSell()) {
            int sellValue = _towerManager.removeTower(_selectedTower);
            _selectedTower = nullptr;
            _upgradeHUD.hide();
            _money += sellValue;
            _hud.setMoney(_money);
            _hud.setMessage("Tower sold for $" + std::to_string(sellValue) + "!");
        }

        TargetMode newMode;
        if (_upgradeHUD.pollTargetModeChanged(newMode)) {
            if (_selectedTower) {
                _selectedTower->setTargetMode(newMode);
            }
        }

        if (_upgradeHUD.pollSetManualAim()) {
            if (auto* mortar = dynamic_cast<MortarTower*>(_selectedTower)) {
                _aimingMortar = true;
                _mortarToAim = mortar;
                _hud.setMessage("Click anywhere on the map to set mortar target");
            }
        }
    }

    // Keep HUD in sync with game state
    int currentLives = _lives - _bloonManager.leakedCount();
    _hud.setMoney(_money);
    _hud.setLives(currentLives);

    // --- Game Over check ---
    if (currentLives <= 0) {
        // Clean up everything before switching state
        _hud.stopUIThread();
        _bloonManager.clear();
        _towerManager.clear();
        _projectileManager.clear();

        // Reset speed multiplier in case fast-forward was active
        GameConfig::instance().setSpeedMultiplier(1.0f);

        _data->machine.addState(std::make_unique<GameOverState>(_data, _currentRound), true);
        return;
    }
}

void GameState::draw(float dt) {
    if (_map) {
        _map->draw(_data->window);
    }

    // Draw the bloon path overlay (toggled in Settings)
    if (_data->settings.showPathDebug && _map) {
        drawPath(_data->window);
    }

    // Draw all placed towers
    _towerManager.draw(_data->window);

    // Draw bloons on top of the map
    _bloonManager.draw(_data->window);

    // Draw active projectiles
    _projectileManager.draw(_data->window);

    // Draw placement cursor overlay (toggled in Settings)
    if (_data->settings.showPlacementOverlay && _map) {
        drawPlacementOverlay(_data->window);
    }

    // Draw tower placement ghost preview (follows cursor)
    if (_placingTower && _placementGhost && _map) {
        bool onLand = _map->isLand(_mousePos.x, _mousePos.y);
        bool onWater = _map->isWater(_mousePos.x, _mousePos.y);
        bool hasSpace = _towerManager.hasSpaceAt(_mousePos);
        bool validPos = (_placementGhost->requiresLand() ? onLand : true) &&
                        (_placementGhost->requiresWater() ? onWater : true) && hasSpace;
        _placementGhost->drawPlacementPreview(_data->window, _mousePos, validPos);
    }

    // Draw mortar target crosshairs and aiming cursor
    _towerManager.drawMortarTargets(_data->window);
    if (_aimingMortar) {
        sf::CircleShape cursor(8.0f);
        cursor.setFillColor(sf::Color::Transparent);
        cursor.setOutlineColor(sf::Color::Cyan);
        cursor.setOutlineThickness(2.0f);
        cursor.setOrigin({8.0f, 8.0f});
        cursor.setPosition(_mousePos);
        _data->window.draw(cursor);
    }

    // Draw the sidebar HUD
    _hud.draw(_data->window);

    // Draw range circle for the selected tower
    if (_upgradeHUD.isVisible() && _selectedTower) {
        _selectedTower->drawRange(_data->window);
    }

    // Draw upgrade HUD on top of everything
    _upgradeHUD.draw(_data->window);

    // Win dialog overlay
    if (_showWinDialog) {
        sf::FloatRect vis = _data->getVisibleRect();
        // Semi-transparent dark overlay
        sf::RectangleShape overlay({vis.size.x, vis.size.y});
        overlay.setPosition(vis.position);
        overlay.setFillColor(sf::Color(0, 0, 0, 160));
        _data->window.draw(overlay);

        // Dialog box
        const float dw = 380.f, dh = 200.f;
        sf::RectangleShape dialog({dw, dh});
        dialog.setPosition({vis.position.x + (vis.size.x - dw) / 2.f,
                            vis.position.y + (vis.size.y - dh) / 2.f});
        dialog.setFillColor(sf::Color(20, 60, 20, 240));
        dialog.setOutlineColor(sf::Color(0, 200, 80));
        dialog.setOutlineThickness(2.f);
        _data->window.draw(dialog);

        try {
            sf::Font font = AssetManager::getFont("default");
            float cx = dialog.getPosition().x;
            float cy = dialog.getPosition().y;

            sf::Text title(font, "You completed the map!", 20);
            title.setFillColor(sf::Color(255, 230, 0));
            sf::FloatRect tb = title.getLocalBounds();
            title.setPosition({cx + (dw - tb.size.x) / 2.f, cy + 18.f});
            _data->window.draw(title);

            sf::Text sub(font, "Continue in Sandbox mode or exit?", 14);
            sub.setFillColor(sf::Color(200, 230, 200));
            sf::FloatRect sb = sub.getLocalBounds();
            sub.setPosition({cx + (dw - sb.size.x) / 2.f, cy + 56.f});
            _data->window.draw(sub);

            // Continue button
            sf::RectangleShape contBtn({150.f, 40.f});
            contBtn.setPosition({cx + 30.f, cy + 120.f});
            contBtn.setFillColor(sf::Color(0, 130, 60));
            contBtn.setOutlineColor(sf::Color(0, 200, 80));
            contBtn.setOutlineThickness(1.f);
            _data->window.draw(contBtn);
            sf::Text contLabel(font, "Sandbox Mode", 14);
            contLabel.setFillColor(sf::Color::White);
            sf::FloatRect cl = contLabel.getLocalBounds();
            contLabel.setPosition({contBtn.getPosition().x + (150.f - cl.size.x) / 2.f,
                                   contBtn.getPosition().y + 10.f});
            _data->window.draw(contLabel);

            // Exit button
            sf::RectangleShape exitBtn({150.f, 40.f});
            exitBtn.setPosition({cx + dw - 180.f, cy + 120.f});
            exitBtn.setFillColor(sf::Color(140, 20, 20));
            exitBtn.setOutlineColor(sf::Color(220, 60, 60));
            exitBtn.setOutlineThickness(1.f);
            _data->window.draw(exitBtn);
            sf::Text exitLabel(font, "Exit to Menu", 14);
            exitLabel.setFillColor(sf::Color::White);
            sf::FloatRect el = exitLabel.getLocalBounds();
            exitLabel.setPosition({exitBtn.getPosition().x + (150.f - el.size.x) / 2.f,
                                   exitBtn.getPosition().y + 10.f});
            _data->window.draw(exitLabel);
        } catch (...) {}
    }
}

void GameState::drawPath(sf::RenderWindow& window) {
    auto waypoints = _map->getScaledWaypoints();
    if (waypoints.size() < 2)
        return;

    // Draw lines between waypoints
    sf::VertexArray lines(sf::PrimitiveType::LineStrip, waypoints.size());
    for (size_t i = 0; i < waypoints.size(); ++i) {
        lines[i].position = waypoints[i];
        lines[i].color = sf::Color(255, 255, 0, 160);  // yellow semi-transparent
    }
    window.draw(lines);

    // Draw small circles at each waypoint
    for (size_t i = 0; i < waypoints.size(); ++i) {
        sf::CircleShape dot(5.0f);
        dot.setFillColor(i == 0 ? sf::Color::Green : (i == waypoints.size() - 1 ? sf::Color::Red : sf::Color::Yellow));
        dot.setOrigin({5.0f, 5.0f});
        dot.setPosition(waypoints[i]);
        window.draw(dot);
    }
}

void GameState::drawPlacementOverlay(sf::RenderWindow& window) {
    // Small indicator showing if the cursor is over a placeable area
    sf::CircleShape cursor(8.0f);
    cursor.setOrigin({8.0f, 8.0f});
    cursor.setPosition(_mousePos);

    if (_map->isLand(_mousePos.x, _mousePos.y)) {
        cursor.setFillColor(sf::Color(0, 200, 0, 120));  // green = land OK
    } else if (_map->isWater(_mousePos.x, _mousePos.y)) {
        cursor.setFillColor(sf::Color(0, 100, 255, 120));  // blue = water OK
    } else {
        cursor.setFillColor(sf::Color(200, 0, 0, 120));  // red = no placement
    }
    cursor.setOutlineColor(sf::Color::White);
    cursor.setOutlineThickness(1.0f);
    window.draw(cursor);
}

void GameState::pause() {
    // No cleanup here — if the user cancels the exit dialog we need to resume intact.
    // Cleanup happens in the destructor when the state is actually removed.
}

void GameState::resume() {
    _exitingToMap = false;  // User cancelled the exit dialog
    _data->window.setView(_data->getScaledView());
}

void GameState::saveGame() {
    GameSave save;
    save.mapId = _mapId;
    save.difficultyMultiplier = GameConfig::instance().getDifficultyMultiplier();
    save.money = _money;
    save.lives = _lives;
    save.currentRound = _currentRound;

    _towerManager.forEachTower([&](const Tower& t) {
        TowerSave ts;
        ts.catalogueIndex = t.getCatalogueIndex();
        auto pos = t.getPosition();
        ts.x = pos.x;
        ts.y = pos.y;
        ts.upgradeLevel = t.getUpgradeLevel();
        ts.targetMode = static_cast<int>(t.getTargetMode());
        ts.totalSpent = t.getTotalSpent();
        if (const auto* m = dynamic_cast<const MortarTower*>(&t)) {
            ts.hasMortarTarget = m->hasTarget();
            if (ts.hasMortarTarget) {
                auto tp = m->getTargetPos();
                ts.mortarTargetX = tp.x;
                ts.mortarTargetY = tp.y;
            }
        }
        save.towers.push_back(ts);
    });

    // Ask the player where to save (OS native dialog — blocks the logic thread,
    // render thread continues so the window stays alive during the dialog).
    std::string path = SaveManager::showSaveDialog();
    if (path.empty()) {
        _hud.setMessage("Save cancelled");
        return;
    }

    _hud.setMessage(SaveManager::save(save, path) ? "Game saved!" : "Save failed!");
}

void GameState::loadFromSave(const GameSave& save) {
    _money = save.money;
    _lives = save.lives;
    _currentRound = save.currentRound;

    GameConfig::instance().setDifficultyMultiplier(save.difficultyMultiplier);
    if (save.difficultyMultiplier <= 1.0f)
        _data->settings.difficulty = Difficulty::Beginner;
    else if (save.difficultyMultiplier <= 1.19f)
        _data->settings.difficulty = Difficulty::Intermediate;
    else
        _data->settings.difficulty = Difficulty::Advanced;

    {
        auto& cfg = GameConfig::instance();
        const int baseRounds = cfg.getInt("game.total_rounds", 50);
        switch (_data->settings.difficulty) {
            case Difficulty::Intermediate:
                _totalRounds = cfg.getInt("game.total_rounds_intermediate", 60);
                break;
            case Difficulty::Advanced:
                _totalRounds = cfg.getInt("game.total_rounds_advanced", 75);
                break;
            case Difficulty::Beginner:
            default:
                _totalRounds = cfg.getInt("game.total_rounds_beginner", baseRounds);
                break;
        }
    }

    _hud.setMoney(_money);
    _hud.setLives(_lives);
    _hud.setRound(_currentRound, _totalRounds);
    {
        float mult = GameConfig::instance().getDifficultyMultiplier();
        std::string diffLabel;
        if      (mult > 1.19f) diffLabel = "ADVANCED";
        else if (mult > 1.01f) diffLabel = "INTERMEDIATE";
        else                   diffLabel = "EASY";
        _hud.setDifficulty(diffLabel);
    }

    for (const auto& ts : save.towers) {
        auto tower = TowerManager::createTower(ts.catalogueIndex);
        if (!tower)
            continue;
        for (int lvl = 1; lvl <= ts.upgradeLevel; ++lvl)
            tower->applyUpgrade(lvl);
        tower->setTargetMode(static_cast<TargetMode>(ts.targetMode));
        tower->addSpent(ts.totalSpent);
        if (auto* m = dynamic_cast<MortarTower*>(tower.get()); m && ts.hasMortarTarget)
            m->setTargetPos({ts.mortarTargetX, ts.mortarTargetY});
        _towerManager.placeTower(std::move(tower), {ts.x, ts.y}, *_map,
                                 /*skipValidation=*/true);
    }
}
