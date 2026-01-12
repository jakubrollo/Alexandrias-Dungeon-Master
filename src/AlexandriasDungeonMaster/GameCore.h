#ifndef GAMECORE_H
#define GAMECORE_H

#include "Constants.h"
#include <atomic>
#include <thread>
#include <chrono>
#include <string>
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Dungeon.h"
#include "DungeonGenerator.h"

/**
 * @brief Enum representing the various states of the game.
 */
enum class GameState {
    Playing, /**< Game is currently playing */
    Paused, /**< Game is paused */
};

/**
 * @class Game
 * @brief Represents the core functionality of the game.
 */
class Game {

public:
    /**
     * @brief Constructor for the Game class.
     * @param givenLevelNumber The level number to start the game with.
     */
    Game(int givenLevelNumber);

    int windowLength, windowWidth; /**< Dimensions of the game window */
    int charInfoLength, charInfoWidth, gameWindowLength, gameWindowWidth; /**< Information about game character and game window */
    int pauseSelectedOption = 0; /**< Selected option when the game is paused */
    bool fullscreen = false; /**< Flag indicating whether the game is in fullscreen mode */

    /**
     * @brief Set the sizes of different elements of the game window.
     * @param window Reference to the game window
     * @param smallerBoxesLength Length of smaller boxes
     * @param smallerBoxesWidth Width of smaller boxes
     * @param gameWindowLength Length of the game window
     * @param gameWindowWidth Width of the game window
     */
    void setWindowSizes(sf::RenderWindow& window, int& smallerBoxesLength, int& smallerBoxesWidth, int& gameWindowLength, int& gameWindowWidth);

    /**
     * @brief Run the game loop.
     * @param window Reference to the game window
     * @return Exit code of the game
     */
    int run(sf::RenderWindow& window);

    /**
     * @brief Initialize player information from a file.
     * @param filename Name of the file containing player information
     */
    void initializePlayerInfo(const std::string& filename);

    /**
     * @brief Save player attributes to a file.
     * @param filename Name of the file to save player attributes
     * @param player Reference to the game character
     */
    void savePlayerAttributes(const std::string& filename, const GameCharacter& player);

    /**
     * @brief Save player information to a file.
     * @param filename Name of the file to save player information
     * @param player Reference to the game character
     */
    void savePlayerInfo(const std::string& filename, const GameCharacter& player);

    /**
     * @brief Load the next level of the game.
     * @param window Reference to the game window
     * @param player Reference to the game character
     */
    void loadNextLevel(sf::RenderWindow& window, const GameCharacter& player);

    /**
     * @brief Set the level number of the game.
     * @param givenLevelNumber The level number to set
     */
    void setLevelNumber(int givenLevelNumber);

private:
    int levelNumber = 1; /**< Current level number */
    sf::Text saveText; /**< Text object for saving game */
    sf::Text menuText; /**< Text object for displaying the menu */
    sf::Font font; /**< Font for text */
    std::string fileName; /**< Name of the file */
    GameState gameState; /**< Current state of the game */
    bool isNextLevel = false; /**< Flag indicating if the next level should be loaded */
    bool isEndOfLevel = false; /**< Flag indicating if the end of level is reached */

    /**
     * @brief Get user input during the game loop.
     * @param window Reference to the game window
     * @param dungeon Reference to the dungeon object
     * @param player Reference to the game character
     */
    void getInput(sf::RenderWindow& window, Dungeon& dungeon, GameCharacter& player);

    /**
     * @brief Handle different actions during the game loop.
     * @param event SFML event object
     * @param window Reference to the game window
     * @param dungeon Reference to the dungeon object
     * @param player Reference to the game character
     */
    void handleActions(sf::Event& event, sf::RenderWindow& window, Dungeon& dungeon, GameCharacter& player);

    /**
     * @brief Toggle fullscreen mode of the game window.
     * @param window Reference to the game window
     * @param player Reference to the game character
     * @param dungeon Reference to the dungeon object
     */
    void toggleFullscreen(sf::RenderWindow& window, GameCharacter& player, Dungeon& dungeon);

    /**
     * @brief Handle mouse click events during the game loop.
     * @param window Reference to the game window
     * @param player Reference to the game character
     * @param dungeon Reference to the dungeon object
     */
    void handleMouseClick(sf::RenderWindow& window, GameCharacter& player, Dungeon& dungeon);

    /**
     * @brief Handle pause menu events during the game loop.
     * @param event SFML event object
     * @param player Reference to the game character
     */
    void handlePauseMenu(sf::Event& event, GameCharacter& player);

    /**
     * @brief Handle movement of the game character.
     * @param dungeon Reference to the dungeon object
     * @param player Reference to the game character
     */
    void handleMovement(Dungeon& dungeon, GameCharacter& player);

    /**
     * @brief Save the current game state.
     * @param player Reference to the game character
     */
    void saveGame(const GameCharacter& player);

    /**
     * @brief Handle the game menu.
     * @param window Reference to the game window
     */
    void handleMenu(sf::RenderWindow& window);
};

#endif // GAMECORE_H
