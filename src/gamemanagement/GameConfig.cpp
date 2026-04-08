#include "GameConfig.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <map>
#include <vector>

// ============================================================
//  Singleton
// ============================================================

GameConfig& GameConfig::instance() {
    static GameConfig cfg;
    return cfg;
}

// ============================================================
//  Helpers
// ============================================================

static std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos)
        return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
    return s;
}

// ============================================================
//  Loading
// ============================================================

bool GameConfig::load(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "GameConfig: cannot open " << path << std::endl;
        return false;
    }

    _data.clear();
    std::string currentSection;
    std::string line;
    int lineNo = 0;

    while (std::getline(file, line)) {
        ++lineNo;
        line = trim(line);

        // Skip empty lines and comments
        if (line.empty() || line[0] == '#' || line[0] == ';')
            continue;

        // Section header: [section_name]
        if (line.front() == '[' && line.back() == ']') {
            currentSection = trim(line.substr(1, line.size() - 2));
            continue;
        }

        // Key = value
        auto eq = line.find('=');
        if (eq == std::string::npos) {
            std::cerr << "GameConfig: malformed line " << lineNo << ": " << line << std::endl;
            continue;
        }

        std::string key = trim(line.substr(0, eq));
        std::string value = trim(line.substr(eq + 1));

        // Strip inline comments (# or ;)
        for (size_t i = 0; i < value.size(); ++i) {
            if (value[i] == '#' || value[i] == ';') {
                value = trim(value.substr(0, i));
                break;
            }
        }

        // Store as "section.key"
        std::string fullKey = currentSection.empty() ? key : (currentSection + "." + key);
        _data[fullKey] = value;
    }

    _loaded = true;
    std::cout << "GameConfig: loaded " << _data.size() << " entries from " << path << std::endl;
    return true;
}

// ============================================================
//  Accessors
// ============================================================

std::string GameConfig::getString(const std::string& key, const std::string& defaultVal) const {
    auto it = _data.find(key);
    return (it != _data.end()) ? it->second : defaultVal;
}

int GameConfig::getInt(const std::string& key, int defaultVal) const {
    auto it = _data.find(key);
    if (it == _data.end())
        return defaultVal;
    try {
        return std::stoi(it->second);
    } catch (...) {
        return defaultVal;
    }
}

float GameConfig::getFloat(const std::string& key, float defaultVal) const {
    auto it = _data.find(key);
    if (it == _data.end())
        return defaultVal;
    try {
        return std::stof(it->second);
    } catch (...) {
        return defaultVal;
    }
}

bool GameConfig::getBool(const std::string& key, bool defaultVal) const {
    auto it = _data.find(key);
    if (it == _data.end())
        return defaultVal;
    std::string v = toLower(it->second);
    if (v == "true" || v == "1" || v == "yes")
        return true;
    if (v == "false" || v == "0" || v == "no")
        return false;
    return defaultVal;
}

bool GameConfig::hasKey(const std::string& key) const {
    return _data.find(key) != _data.end();
}

// ============================================================
//  Setters
// ============================================================

void GameConfig::setString(const std::string& key, const std::string& value) {
    _data[key] = value;
}

void GameConfig::setInt(const std::string& key, int value) {
    _data[key] = std::to_string(value);
}

void GameConfig::setFloat(const std::string& key, float value) {
    _data[key] = std::to_string(value);
}

void GameConfig::setBool(const std::string& key, bool value) {
    _data[key] = value ? "true" : "false";
}

// ============================================================
//  Save
// ============================================================

bool GameConfig::save(const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cerr << "GameConfig: cannot open " << path << " for writing" << std::endl;
        return false;
    }

    // Group entries by section
    std::map<std::string, std::vector<std::pair<std::string, std::string>>> sections;

    for (const auto& [fullKey, value] : _data) {
        auto dot = fullKey.find('.');
        if (dot != std::string::npos) {
            std::string section = fullKey.substr(0, dot);
            std::string key = fullKey.substr(dot + 1);
            sections[section].emplace_back(key, value);
        } else {
            sections[""].emplace_back(fullKey, value);
        }
    }

    // Write sections to file
    for (const auto& [section, pairs] : sections) {
        if (!section.empty()) {
            file << "[" << section << "]\n";
        }
        for (const auto& [key, value] : pairs) {
            file << key << " = " << value << "\n";
        }
        file << "\n";
    }

    std::cout << "GameConfig: saved " << _data.size() << " entries to " << path << std::endl;
    return true;
}

void GameConfig::dump() const {
    std::cout << "=== GameConfig dump ===" << std::endl;
    for (const auto& [key, val] : _data) {
        std::cout << "  " << key << " = " << val << std::endl;
    }
    std::cout << "=======================" << std::endl;
}
