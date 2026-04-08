#pragma once

#include <string>
#include <vector>
#include <optional>

/// Per-tower data stored in a save file.
struct TowerSave {
    int catalogueIndex = -1;
    float x = 0, y = 0;
    int upgradeLevel = 0;
    int targetMode = 0;  ///< TargetMode cast to int
    int totalSpent = 0;
    // MortarTower-specific (only valid when hasMortarTarget == true)
    float mortarTargetX = 0, mortarTargetY = 0;
    bool hasMortarTarget = false;
};

/// Full game save snapshot.
struct GameSave {
    int version = 1;
    int mapId = 1;
    float difficultyMultiplier = 1.0f;
    int money = 0;
    int lives = 0;
    int currentRound = 0;
    std::vector<TowerSave> towers;
};

/**
 * @class SaveManager
 * @brief Helpers for writing/reading JSON save files with OS-native file dialogs.
 *
 * Save files are JSON (nlohmann/json).  The default save directory is "saves/"
 * relative to the working directory, but the player can choose any location via
 * the OS file picker (portable-file-dialogs → zenity on Linux, Win32 on Windows).
 */
class SaveManager {
public:
    static const std::string DEFAULT_SAVE_DIR;  ///< "saves/"

    /// Returns true if any *.json file exists in DEFAULT_SAVE_DIR.
    static bool hasSave();

    // ---- OS-native file dialogs (block until user confirms/cancels) ----

    /// Show a "Save As" dialog.
    /// @return Chosen file path (with .json appended if missing), or "" on cancel.
    static std::string showSaveDialog();

    /// Show an "Open File" dialog.
    /// @return Chosen file path, or "" on cancel.
    static std::string showOpenDialog();

    // ---- Serialisation ----

    /// Write @p data to @p path.  Creates parent directories as needed.
    /// @return true on success.
    static bool save(const GameSave& data, const std::string& path);

    /// Read a save from @p path.
    /// @return The loaded save, or std::nullopt if missing or corrupt.
    static std::optional<GameSave> load(const std::string& path);
};
