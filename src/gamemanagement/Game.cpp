#include "Game.hpp"
#include "GameConfig.hpp"
#include "MenuState.hpp"
#include <iostream>

Game::Game(int width, int height, std::string title) {
    // Load unified config file first
    GameConfig::instance().load("config.ini");

    // Get desktop resolution for DPI-aware scaling
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();

    // Calculate default scale factor based on desktop resolution (HiDPI detection)
    float defaultScale = 1.0f;
    if (desktop.size.y >= 2160) {
        // 4K or higher displays
        defaultScale = 2.0f;
    } else if (desktop.size.y >= 1440) {
        // QHD displays
        defaultScale = 1.5f;
    } else if (desktop.size.y >= 1080) {
        // Full HD displays
        defaultScale = 1.0f;
    } else {
        defaultScale = 0.75f;
    }

    // Load saved scale factor, or use calculated default for HiDPI displays
    _data->settings.scaleFactor = GameConfig::instance().getFloat("display.scale_factor", defaultScale);

    // Set window size to match virtual resolution scaled for current DPI
    int windowWidth = static_cast<int>(GameData::VIRTUAL_WIDTH * _data->settings.scaleFactor);
    int windowHeight = static_cast<int>(GameData::VIRTUAL_HEIGHT * _data->settings.scaleFactor);

    // Ensure window fits on screen (90% max)
    int maxWidth = static_cast<int>(desktop.size.x * 0.9f);
    int maxHeight = static_cast<int>(desktop.size.y * 0.9f);

    if (windowWidth > maxWidth || windowHeight > maxHeight) {
        float scaleDown =
            std::min(static_cast<float>(maxWidth) / windowWidth, static_cast<float>(maxHeight) / windowHeight);
        windowWidth = static_cast<int>(windowWidth * scaleDown);
        windowHeight = static_cast<int>(windowHeight * scaleDown);
    }

    _data->window.create(
        sf::VideoMode({static_cast<unsigned int>(windowWidth), static_cast<unsigned int>(windowHeight)}), title,
        sf::Style::Default);
    _data->window.setFramerateLimit(60);

    // Set initial view with proper scaling
    _data->window.setView(_data->getScaledView());

    // Initialize with the MenuState
    _data->machine.addState(std::make_unique<MenuState>(_data));

    _isRunning = true;
}

Game::~Game() {
    _isRunning = false;
    if (_logicThread.joinable()) {
        _logicThread.join();
    }
}

void Game::run() {
    // Start the logic thread
    _logicThread = std::thread(&Game::logicLoop, this);

    // Main Thread: Rendering and Event Polling
    while (_data->window.isOpen()) {
        {
            std::lock_guard<std::mutex> lock(_data->gameMutex);
            _data->machine.processStateChanges();

            // If no states remain, close the window gracefully
            if (!_data->machine.hasActiveState()) {
                _data->window.close();
                continue;
            }
        }

        // Handle Input in current state
        // Note: Input usually needs to be handled in the main thread for SFML
        {
            std::lock_guard<std::mutex> lock(_data->gameMutex);
            if (_data->machine.hasActiveState()) {
                try {
                    _data->machine.getActiveState()->handleInput();
                } catch (const std::exception& e) {
                    std::cerr << "Exception in handleInput(): " << e.what() << std::endl;
                } catch (...) {
                    std::cerr << "Unknown exception in handleInput()" << std::endl;
                }
            }
        }

        // Render Phase
        _data->window.clear();

        {
            // Lock mutex while drawing to ensure logic thread doesn't change data mid-draw
            std::lock_guard<std::mutex> lock(_data->gameMutex);
            if (_data->machine.hasActiveState()) {
                try {
                    _data->machine.getActiveState()->draw(0.0f);  // dt not strictly needed for draw
                } catch (const std::exception& e) {
                    std::cerr << "Exception in draw(): " << e.what() << std::endl;
                } catch (...) {
                    std::cerr << "Unknown exception in draw()" << std::endl;
                }
            }
        }

        _data->window.display();
    }
}

void Game::logicLoop() {
    sf::Clock clock;

    while (_isRunning) {
        float dt = clock.restart().asSeconds();

        // Cap logic update rate if necessary, or let it run free
        // For now, we just update

        {
            // Lock mutex for updates
            std::lock_guard<std::mutex> lock(_data->gameMutex);

            if (_data->machine.hasActiveState()) {
                try {
                    _data->machine.getActiveState()->update(dt);
                } catch (const std::exception& e) {
                    std::cerr << "Exception in update(): " << e.what() << std::endl;
                } catch (...) {
                    std::cerr << "Unknown exception in update()" << std::endl;
                }
            }
        }

        // Sleep briefly to prevent 100% CPU usage on logic thread if simple
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

sf::View GameData::getScaledView() const {
    sf::Vector2u windowSize = window.getSize();
    float windowWidth = static_cast<float>(windowSize.x);
    float windowHeight = static_cast<float>(windowSize.y);

    // Apply scale factor to view size (not window size)
    // Higher scale factor = larger UI elements = smaller view area (zoomed in)
    // Lower scale factor = smaller UI elements = larger view area (zoomed out)
    float scaledViewWidth = VIRTUAL_WIDTH / settings.scaleFactor;
    float scaledViewHeight = VIRTUAL_HEIGHT / settings.scaleFactor;

    // Center the view on the virtual coordinate space
    // This ensures buttons positioned at virtual center remain centered
    float viewLeft = (VIRTUAL_WIDTH - scaledViewWidth) / 2.0f;
    float viewTop = (VIRTUAL_HEIGHT - scaledViewHeight) / 2.0f;

    // Calculate aspect ratios
    float windowRatio = windowWidth / windowHeight;
    float viewRatio = scaledViewWidth / scaledViewHeight;

    // Create view with scaled dimensions, centered on virtual space
    sf::View view(sf::FloatRect({viewLeft, viewTop}, {scaledViewWidth, scaledViewHeight}));

    // Letterbox/pillarbox calculation
    float viewportWidth = 1.0f;
    float viewportHeight = 1.0f;
    float viewportX = 0.0f;
    float viewportY = 0.0f;

    if (windowRatio > viewRatio) {
        // Window is wider than view - pillarbox (black bars on sides)
        viewportWidth = viewRatio / windowRatio;
        viewportX = (1.0f - viewportWidth) / 2.0f;
    } else {
        // Window is taller than view - letterbox (black bars on top/bottom)
        viewportHeight = windowRatio / viewRatio;
        viewportY = (1.0f - viewportHeight) / 2.0f;
    }

    view.setViewport(sf::FloatRect({viewportX, viewportY}, {viewportWidth, viewportHeight}));
    return view;
}

sf::FloatRect GameData::getVisibleRect() const {
    float w = VIRTUAL_WIDTH / settings.scaleFactor;
    float h = VIRTUAL_HEIGHT / settings.scaleFactor;
    float left = (VIRTUAL_WIDTH - w) / 2.0f;
    float top = (VIRTUAL_HEIGHT - h) / 2.0f;
    return sf::FloatRect({left, top}, {w, h});
}

float GameData::maxSafeScale(float requiredHeight) {
    if (requiredHeight <= 0.0f)
        return 2.0f;
    return VIRTUAL_HEIGHT / requiredHeight;
}

void GameData::applyScaleFactor() {
    // Apply scale factor by updating the view, not resizing the window
    // This scales UI elements while keeping the window size constant
    window.setView(getScaledView());
}