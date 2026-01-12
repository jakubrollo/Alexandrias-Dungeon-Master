#include "GameCore.h"
#include "DungeonGenerator.h"
#include "Constants.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <iomanip>
#include <ctime>


Game::Game(int givenLevelNumber) : windowLength(0), windowWidth(0), charInfoLength(0), charInfoWidth(0),
gameWindowLength(0), gameWindowWidth(0), gameState(GameState::Playing),levelNumber(givenLevelNumber) {
    if (!font.loadFromFile("8bitOperatorPlus-Bold.ttf")) {
        std::cerr << "Failed to load font!" << std::endl;
        exit(EXIT_FAILURE);
    }

    saveText.setFont(font);
    saveText.setString("Save Game");
    saveText.setCharacterSize(30);
    saveText.setFillColor(sf::Color::White);

    menuText.setFont(font);
    menuText.setString("Main Menu");
    menuText.setCharacterSize(30);
    menuText.setFillColor(sf::Color::White);
}

void Game::initializePlayerInfo(const std::string& filename) {
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return;
    }
    // Write initial player info: posX posY Player HP ArmorPoints Sword modifier Armor modifier Lantern modifier
    file << " 100 0 0 0 0" << std::endl;
    file.close();
}

void Game::savePlayerAttributes(const std::string& filename, const GameCharacter& player) {
    std::ofstream file(filename, std::ios::app); // Open file in append mode
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return;
    }

    // Write player attributes: HP ArmorPoints SwordModifier ArmorModifier LanternModifier
    file << " " << player.hp << " " << player.armorPoints << " "
        << (player.sword ? player.sword->modifier : 0) << " "  // Check if sword is nullptr
        << (player.armor ? player.armor->modifier : 0) << " "  // Check if armor is nullptr
        << (player.lantern ? player.lantern->modifier : 0) << std::endl;  // Check if lantern is nullptr

    file.close();
}

void Game::savePlayerInfo(const std::string& filename, const GameCharacter& player) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return;
    }

    // Write player info: posX posY Player HP ArmorPoints Sword modifier Armor modifier Lantern modifier
    file << player.posX << " " << player.posY << " Player "
        << player.hp << " " << player.armorPoints << " "
        << (player.sword ? player.sword->modifier : 0) << " "  // Check if sword is nullptr
        << (player.armor ? player.armor->modifier : 0) << " "  // Check if armor is nullptr
        << (player.lantern ? player.lantern->modifier : 0) << std::endl;  // Check if lantern is nullptr

    file.close();
}

void Game::setWindowSizes(sf::RenderWindow& window, int& charInfoLength, int& charInfoWidth, int& gameWindowLength, int& gameWindowWidth) {
    sf::Vector2u windowSize = window.getSize();
    windowLength = windowSize.y;
    windowWidth = windowSize.x;
    charInfoLength = windowLength * 0.17;
    charInfoWidth = 3 * charInfoLength;
    gameWindowLength = windowLength;
    gameWindowWidth = windowWidth;
}

void Game::setLevelNumber(int givenLevelNumber) {
    levelNumber = givenLevelNumber;
};


int Game::run(sf::RenderWindow& window) {
    window.setFramerateLimit(60);
    isNextLevel = false;
    isEndOfLevel = false;
    setWindowSizes(window, charInfoLength, charInfoWidth, gameWindowLength, gameWindowWidth);
    GameCharacter player(gameWindowWidth, gameWindowLength, charInfoWidth, charInfoLength, "items.png");

    std::vector<int> walkableTiles = { 1, 2 };
    sf::Vector2u tileSize(tileSizeConst, tileSizeConst);
    Dungeon dungeon(gameWindowWidth, gameWindowLength, player, tileSize, walkableTiles);

    sf::Clock clock;
    sf::Time elapsed = clock.restart();

    int direction = 0;

    if (!dungeon.load("tileset.png", "level.txt", "enemies.png", "enemies.txt", "items.png", "player.txt", levelNumber))
        return -1;
    dungeon.update();

    while (window.isOpen()) {
        getInput(window, dungeon, player);
        if (isEndOfLevel) {
            break;
        }
        if (gameState==GameState::Playing) {
            elapsed = clock.getElapsedTime();
            if (elapsed.asMilliseconds() >= 10) {
                dungeon.update();
                elapsed = clock.restart();
            }
        }

        if (player.hp <= 0) {
            break;
        }
        window.clear(sf::Color::Black);

        window.draw(dungeon,&(dungeon.getShader()));
        player.DisplayInventory(window);

        if (gameState == GameState::Paused) {
            handleMenu(window);
            if (isEndOfLevel) {
                break;
            }
        }
        window.display();
    }
    if (isNextLevel) {
        loadNextLevel(window, player);
    }

    return 0;
}

void Game::getInput(sf::RenderWindow& window, Dungeon& dungeon, GameCharacter& player) {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        else if (event.type == sf::Event::Resized) {
            sf::FloatRect visibleArea(0, 0, event.size.width, event.size.height);
            window.setView(sf::View(visibleArea));
            setWindowSizes(window, charInfoLength, charInfoWidth, gameWindowLength, gameWindowWidth);
            player.setGameSizes(gameWindowWidth, gameWindowLength, charInfoWidth, charInfoLength);
            dungeon.setSizes(gameWindowWidth, gameWindowLength);
        }
        else if (event.key.code == sf::Keyboard::Escape && sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
            if (gameState == GameState::Playing) {
                gameState = GameState::Paused;
            }
            else if (gameState == GameState::Paused) {
                gameState = GameState::Playing;
            }
        }
        else if (gameState == GameState::Paused && event.type == sf::Event::KeyPressed) {
                handlePauseMenu(event, player);
        }
    }

    if (gameState == GameState::Playing) {
        handleMovement(dungeon, player);
        handleActions(event, window, dungeon, player);
    }
}


void Game::handleMovement(Dungeon& dungeon, GameCharacter& player) {
    static sf::Clock movementCooldown;
    static const sf::Time movementCooldownDuration = sf::milliseconds(200);

    if (movementCooldown.getElapsedTime() < movementCooldownDuration) {
        return;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) && dungeon.isWalkable(player.posX + 1, player.posY)) {
        player.posX++;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) && dungeon.isWalkable(player.posX - 1, player.posY)) {
        player.posX--;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) && dungeon.isWalkable(player.posX, player.posY + 1)) {
        player.posY++;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && dungeon.isWalkable(player.posX, player.posY - 1)) {
        player.posY--;
    }
    else {
        return;
    }

    movementCooldown.restart();
}



void Game::handleActions(sf::Event& event, sf::RenderWindow& window, Dungeon& dungeon, GameCharacter& player) {
    if (event.key.code == sf::Keyboard::E) {
        if (!dungeon.pickItem(player) && dungeon.isExit(player.posX, player.posY)) {
            isNextLevel = true;
            isEndOfLevel = true;
        }
    }
    else if (event.key.code == sf::Keyboard::F) {
        toggleFullscreen(window, player, dungeon);
    }
    else if (event.mouseButton.button == sf::Mouse::Left && sf::Mouse::isButtonPressed(sf::Mouse::Left)) { // if this "&& sf::Mouse::isButtonPressed(sf::Mouse::Left)" is removed the attack is also interesting
        handleMouseClick(window, player, dungeon);
    }
}

void Game::toggleFullscreen(sf::RenderWindow& window, GameCharacter& player, Dungeon& dungeon) {
    fullscreen = !fullscreen;
    if (fullscreen) {
        window.create(sf::VideoMode::getFullscreenModes()[0], "Alexandria's Dungeon Master", sf::Style::Fullscreen);
    }
    else {
        window.create(sf::VideoMode(gameWindowWidth, gameWindowLength), "Alexandria's Dungeon Master", sf::Style::Default);
    }
    setWindowSizes(window, charInfoLength, charInfoWidth, gameWindowLength, gameWindowWidth);
    player.setGameSizes(gameWindowWidth, gameWindowLength, charInfoWidth, charInfoLength);
    dungeon.setSizes(gameWindowWidth, gameWindowLength);
}

void Game::handleMouseClick(sf::RenderWindow& window, GameCharacter& player, Dungeon& dungeon) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Vector2f screenCenter = sf::Vector2f(window.getSize().x / 2.0f, window.getSize().y / 2.0f);
    sf::Vector2f direction = sf::Vector2f(mousePos) - screenCenter;

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length != 0) {
        direction /= length;
    }

    direction.x = std::round(direction.x);
    direction.y = std::round(direction.y);

    int targetX = player.posX + static_cast<int>(direction.x);
    int targetY = player.posY + static_cast<int>(direction.y);

    player.attack(targetX, targetY, dungeon);
}


void Game::handlePauseMenu(sf::Event& event, GameCharacter& player) {
    static sf::Clock escapeCooldown;
    static const sf::Time escapeCooldownDuration = sf::milliseconds(200);

    if (escapeCooldown.getElapsedTime() < escapeCooldownDuration) {
        return;
    }

    if (event.key.code == sf::Keyboard::W || event.key.code == sf::Keyboard::Up) {
        pauseSelectedOption = (pauseSelectedOption - 1 + 2) % 2;
        escapeCooldown.restart();
    }
    else if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S) {
        pauseSelectedOption = (pauseSelectedOption + 1) % 2;
        escapeCooldown.restart();
    }
    else if (event.key.code == sf::Keyboard::Return) {
        if (pauseSelectedOption == 0) {
            saveGame(player);
            gameState = GameState::Playing;
        }
        else if (pauseSelectedOption == 1) {
            isEndOfLevel = true;
        }
    }
    return;
}



void Game::saveGame(const GameCharacter& player) {
    // Get the current date and time
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);

    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d_%H-%M-%S");
    std::string folderName = ss.str();

    // Create the "saves" directory if it doesn't exist
    std::filesystem::create_directory("saves");

    // Create the new save folder
    std::string saveFolderPath = "saves/" + folderName;
    std::filesystem::create_directory(saveFolderPath);

    // Save the player information
    std::string playerInfoPath = saveFolderPath + "/player.txt";
    savePlayerInfo(playerInfoPath, player);

    std::filesystem::copy_file("enemies.txt", saveFolderPath + "/enemies.txt", std::filesystem::copy_options::overwrite_existing);
    std::filesystem::copy_file("level.txt", saveFolderPath + "/level.txt", std::filesystem::copy_options::overwrite_existing);

    // Save the level number
    std::string extraDataPath = saveFolderPath + "/extraData.txt";
    std::ofstream extraDataFile(extraDataPath);
    if (!extraDataFile.is_open()) {
        std::cerr << "Failed to open file: " << extraDataPath << std::endl;
        return;
    }
    extraDataFile << levelNumber << std::endl;
    extraDataFile.close();
}


void Game::loadNextLevel(sf::RenderWindow& window, const GameCharacter& player) {
    int roomSize = 15 + levelNumber;
    levelNumber++;
    DungeonGenerator generator(roomSize);
    generator.generate("level.txt", "player.txt", "enemies.txt");
    savePlayerAttributes("player.txt", player);
    run(window);
}

void Game::handleMenu(sf::RenderWindow& window) {
    // Pause the game loop
    switch (pauseSelectedOption) {
    case 0:
        saveText.setFillColor(sf::Color::Red);
        menuText.setFillColor(sf::Color::White);
        break;
    case 1:
        saveText.setFillColor(sf::Color::White);
        menuText.setFillColor(sf::Color::Red);
        break;
    }

    // Create a semi-transparent background for the menu
    sf::RectangleShape menuBackground(sf::Vector2f(300, 150));

    // Calculate the center position
    sf::Vector2u windowSize = window.getSize();
    float centerX = windowSize.x / 2.0f;
    float centerY = windowSize.y / 2.0f;
    const float menuWidth = 300.0f;
    const float menuHeight = 150.0f;
    menuBackground.setFillColor(sf::Color(0, 0, 0, 200)); // Semi-transparent black
    menuBackground.setPosition(centerX - menuWidth / 2.0f, centerY - menuHeight / 2.0f);

    saveText.setPosition(centerX - saveText.getLocalBounds().width / 2, centerY - saveText.getLocalBounds().height / 2 - 25);
    menuText.setPosition(centerX - menuText.getLocalBounds().width / 2, centerY - menuText.getLocalBounds().height / 2 + 25);

    window.draw(menuBackground);
    window.draw(saveText);
    window.draw(menuText);
}
