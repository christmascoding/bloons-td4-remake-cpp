#pragma once

#include "State.hpp"
#include "Map.hpp"
#include "BloonManager.hpp"
#include "GameHUD.hpp"
#include "UpgradeHUD.hpp"
#include "TowerManager.hpp"
#include "ProjectileManager.hpp"
#include "Tower.hpp"
#include "MortarTower.hpp"
#include "GameConfig.hpp"
#include "SaveManager.hpp"
#include <memory>
#include <optional>

/**
 * @class GameState
 * @brief Main gameplay state
 *
 * Handles the actual game loop with tower placement, balloon waves,
 * and all gameplay mechanics. This is where the actual TD game happens.
 */
class GameState : public State {
public:
    GameState(GameDataRef data, int mapId, std::optional<GameSave> pendingSave = std::nullopt);
    ~GameState() override;

    void init() override;
    void handleInput() override;
    void update(float dt) override;
    void draw(float dt) override;
    void pause() override;
    void resume() override;

private:
    void drawPath(sf::RenderWindow& window);
    void drawPlacementOverlay(sf::RenderWindow& window);
    void saveGame();
    void loadFromSave(const GameSave& save);

    GameDataRef _data;
    int _mapId;
    std::unique_ptr<Map> _map;
    BloonManager _bloonManager;
    GameHUD _hud;
    UpgradeHUD _upgradeHUD;
    sf::Vector2f _mousePos;

    bool _waveStarted = false;

    // Game state (initialised from config in init())
    int _money = 650;
    int _lives = 200;
    int _currentRound = 0;
    int _totalRounds = 50;

    // Tower management
    TowerManager _towerManager;
    ProjectileManager _projectileManager;

    // Placement mode
    bool _placingTower = false;
    int _placingTowerIndex = -1;
    std::unique_ptr<Tower> _placementGhost;  // preview tower (not yet placed)

    // Selected tower (for upgrade HUD)
    Tower* _selectedTower = nullptr;

    // Mortar aiming mode — set when player clicks a placed MortarTower
    bool _aimingMortar = false;
    MortarTower* _mortarToAim = nullptr;  // non-owning, owned by TowerManager

    bool _exitingToMap = false;  // Set when user confirms exit via ESC

    // Win condition
    bool _sandboxMode = false;     // true after player chooses to continue past final round
    bool _showWinDialog = false;   // overlay shown when final round is cleared

    std::optional<GameSave> _pendingSave;  // non-empty when loading from a save file
};
