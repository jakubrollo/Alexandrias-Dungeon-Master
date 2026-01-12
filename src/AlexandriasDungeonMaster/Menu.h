#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include "GameCore.h"

/**
 * @brief The Menu class represents the main menu of the game.
 *
 * This class handles user input, updates menu state, and renders the menu to the window.
 */
class Menu {
public:
    /**
     * @brief Constructs a new Menu object.
     *
     * @param windowLength The length of the game window.
     * @param windowHeight The height of the game window.
     */
    Menu(int windowLength, int windowHeight);

    /**
     * @brief Runs the main menu loop.
     */
    void run();

private:
    /**
     * @brief Handles user input events.
     */
    void handleInput();

    /**
     * @brief Updates the menu state.
     */
    void update();

    /**
     * @brief Renders the menu to the game window.
     */
    void render();

    /**
     * @brief Loads the game menu.
     */
    void loadGameMenu();

    /**
     * @brief Handles input events specific to the load game menu.
     *
     * @param event The SFML event object.
     * @param game The Game object.
     */
    void handleLoadInput(sf::Event& event, Game& game);

    /**
     * @brief Renders the load game menu.
     */
    void renderLoadMenu();

    /**
     * @brief Resizes the game window.
     *
     * @param windowLength The new length of the game window.
     * @param windowHeight The new height of the game window.
     */
    void resize(int windowLength, int windowHeight);

    sf::RenderWindow window; /**< The SFML RenderWindow object representing the game window. */
    sf::Font font; /**< The SFML Font object for text rendering. */
    sf::Text titleText; /**< The SFML Text object for the menu title. */
    sf::Text newGameText; /**< The SFML Text object for the new game option. */
    sf::Text loadText; /**< The SFML Text object for the load game option. */
    sf::Text exitText; /**< The SFML Text object for the exit option. */

    int selectedOption; /**< The index of the currently selected menu option. */
    bool fullscreen; /**< Flag indicating whether the game window is in fullscreen mode. */
    bool inLoadMenu = false; /**< Flag indicating whether the load game menu is currently active. */
    std::vector<std::string> saveFolders; /**< Vector containing the names of save folders. */
    int selectedSaveOption = 0; /**< The index of the currently selected save game option. */
    int loadMenuOffset = 0; /**< The offset used for scrolling the load game menu. */
    static const int maxVisibleOptions = 10; /**< The maximum number of visible loadd menu options. */
};

#endif // MENU_H
