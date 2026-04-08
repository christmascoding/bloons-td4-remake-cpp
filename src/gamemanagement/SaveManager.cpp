#include "SaveManager.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <filesystem>
#include <iostream>

#ifdef _WIN32
  #include <windows.h>
  #include <commdlg.h>
  // Convert UTF-8 std::string to std::wstring
  static std::wstring toWide(const std::string& s) {
      if (s.empty()) return {};
      int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
      std::wstring w(n - 1, L'\0');
      MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, w.data(), n);
      return w;
  }
  // Convert std::wstring to UTF-8 std::string
  static std::string fromWide(const wchar_t* w) {
      int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
      std::string s(n - 1, '\0');
      WideCharToMultiByte(CP_UTF8, 0, w, -1, s.data(), n, nullptr, nullptr);
      return s;
  }
#else
  #include <portable-file-dialogs.h>
#endif

using json = nlohmann::json;

const std::string SaveManager::DEFAULT_SAVE_DIR = "saves/";

// ============================================================
//  hasSave — true if any *.json file exists in saves/
// ============================================================

bool SaveManager::hasSave() {
    if (!std::filesystem::exists(DEFAULT_SAVE_DIR))
        return false;
    for (const auto& entry : std::filesystem::directory_iterator(DEFAULT_SAVE_DIR)) {
        if (entry.path().extension() == ".json")
            return true;
    }
    return false;
}

// ============================================================
//  Native file dialogs
// ============================================================

std::string SaveManager::showSaveDialog() {
    std::filesystem::create_directories(DEFAULT_SAVE_DIR);

#ifdef _WIN32
    // On Windows, GetSaveFileNameW must NOT have COM pre-initialized with
    // COINIT_MULTITHREADED (which pfd does) — that causes silent failure.
    // Call the Win32 API directly instead.
    wchar_t filename[MAX_PATH] = L"save.json";

    std::wstring wInitDir = toWide(
        std::filesystem::absolute(DEFAULT_SAVE_DIR).string());

    OPENFILENAMEW ofn = {};
    ofn.lStructSize    = sizeof(ofn);
    ofn.hwndOwner      = nullptr;
    ofn.lpstrFilter    = L"Save files (*.json)\0*.json\0All files\0*\0\0";
    ofn.lpstrFile      = filename;
    ofn.nMaxFile       = MAX_PATH;
    ofn.lpstrInitialDir = wInitDir.c_str();
    ofn.lpstrTitle     = L"Save Game";
    ofn.Flags          = OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR | OFN_EXPLORER;

    if (GetSaveFileNameW(&ofn) == 0) {
        DWORD err = CommDlgExtendedError();
        std::cerr << "[SaveManager] GetSaveFileNameW failed, CommDlgExtendedError=0x"
                  << std::hex << err << std::dec << "\n";
        return "";
    }

    std::string result = fromWide(filename);
#else
    std::vector<std::string> filters = {"Save files (*.json)", "*.json", "All files", "*"};
    std::string result = pfd::save_file("Save Game", DEFAULT_SAVE_DIR + "save.json", filters).result();
    if (result.empty()) return "";
#endif

    // Ensure .json extension
    std::filesystem::path p(result);
    if (p.extension() != ".json")
        result += ".json";
    return result;
}

std::string SaveManager::showOpenDialog() {
    std::string startDir = std::filesystem::exists(DEFAULT_SAVE_DIR)
                           ? DEFAULT_SAVE_DIR : ".";

#ifdef _WIN32
    wchar_t filename[MAX_PATH] = {};

    std::wstring wInitDir = toWide(
        std::filesystem::absolute(startDir).string());

    OPENFILENAMEW ofn = {};
    ofn.lStructSize    = sizeof(ofn);
    ofn.hwndOwner      = nullptr;
    ofn.lpstrFilter    = L"Save files (*.json)\0*.json\0All files\0*\0\0";
    ofn.lpstrFile      = filename;
    ofn.nMaxFile       = MAX_PATH;
    ofn.lpstrInitialDir = wInitDir.c_str();
    ofn.lpstrTitle     = L"Load Game";
    ofn.Flags          = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_EXPLORER;

    if (GetOpenFileNameW(&ofn) == 0) {
        DWORD err = CommDlgExtendedError();
        std::cerr << "[SaveManager] GetOpenFileNameW failed, CommDlgExtendedError=0x"
                  << std::hex << err << std::dec << "\n";
        return "";
    }

    return fromWide(filename);
#else
    std::vector<std::string> filters = {"Save files (*.json)", "*.json", "All files", "*"};
    auto results = pfd::open_file("Load Game", startDir, filters).result();
    return results.empty() ? "" : results[0];
#endif
}

// ============================================================
//  Serialisation helpers (shared by save())
// ============================================================

static json towerToJson(const TowerSave& t) {
    json jt;
    jt["index"] = t.catalogueIndex;
    jt["x"] = t.x;
    jt["y"] = t.y;
    jt["upgradeLevel"] = t.upgradeLevel;
    jt["targetMode"] = t.targetMode;
    jt["totalSpent"] = t.totalSpent;
    if (t.hasMortarTarget) {
        jt["hasMortarTarget"] = true;
        jt["mortarTargetX"] = t.mortarTargetX;
        jt["mortarTargetY"] = t.mortarTargetY;
    }
    return jt;
}

static TowerSave towerFromJson(const json& jt) {
    TowerSave ts;
    ts.catalogueIndex = jt.at("index").get<int>();
    ts.x = jt.at("x").get<float>();
    ts.y = jt.at("y").get<float>();
    ts.upgradeLevel = jt.at("upgradeLevel").get<int>();
    ts.targetMode = jt.at("targetMode").get<int>();
    ts.totalSpent = jt.at("totalSpent").get<int>();
    ts.hasMortarTarget = jt.value("hasMortarTarget", false);
    if (ts.hasMortarTarget) {
        ts.mortarTargetX = jt.at("mortarTargetX").get<float>();
        ts.mortarTargetY = jt.at("mortarTargetY").get<float>();
    }
    return ts;
}

// ============================================================
//  save()
// ============================================================

bool SaveManager::save(const GameSave& data, const std::string& path) {
    try {
        std::filesystem::path p(path);
        if (p.has_parent_path())
            std::filesystem::create_directories(p.parent_path());

        json j;
        j["version"] = data.version;
        j["mapId"] = data.mapId;
        j["difficultyMultiplier"] = data.difficultyMultiplier;
        j["money"] = data.money;
        j["lives"] = data.lives;
        j["currentRound"] = data.currentRound;

        j["towers"] = json::array();
        for (const auto& t : data.towers)
            j["towers"].push_back(towerToJson(t));

        std::ofstream file(path);
        if (!file.is_open()) {
            std::cerr << "SaveManager: cannot open " << path << " for writing\n";
            return false;
        }
        file << j.dump(2);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "SaveManager::save failed: " << e.what() << "\n";
        return false;
    }
}

// ============================================================
//  load()
// ============================================================

std::optional<GameSave> SaveManager::load(const std::string& path) {
    try {
        std::ifstream file(path);
        if (!file.is_open())
            return std::nullopt;

        json j = json::parse(file);

        GameSave data;
        data.version = j.value("version", 1);
        data.mapId = j.at("mapId").get<int>();
        data.difficultyMultiplier = j.at("difficultyMultiplier").get<float>();
        data.money = j.at("money").get<int>();
        data.lives = j.at("lives").get<int>();
        data.currentRound = j.at("currentRound").get<int>();

        for (const auto& jt : j.at("towers"))
            data.towers.push_back(towerFromJson(jt));

        return data;
    } catch (const std::exception& e) {
        std::cerr << "SaveManager::load failed: " << e.what() << "\n";
        return std::nullopt;
    }
}
