#ifndef GAMECHARACTER_H
#define GAMECHARACTER_H

#include <iostream>
#include <SFML/Graphics.hpp> 
#include "Dungeon.h"
#include "Item.h"

class Dungeon; // Forward declaration
class Game; // Forward declaration
class Enemy; // Forward declaration

/**
 * @class GameCharacter
 * @brief Represents the main character of the game.
 */
class GameCharacter {
    friend Game; // Allow Game class to access private members
    friend Dungeon; // Allow Dungeon class to access private members

private:
    int gameWindowWidth = 1; /**< Width of the game window */
    int gameWindowLength = 1; /**< Length of the game window */
    int characterWindowWidth = 1; /**< Width of the character window */
    int characterWindowLength = 1; /**< Length of the character window */
    sf::Texture i_tileset; /**< Texture for item set */
    sf::Texture profile_simple; /**< Texture for simple profile */
    sf::Texture profile_helmet; /**< Texture for profile with helmet */

    int posX = 3; /**< X-coordinate of the character */
    int posY = 3; /**< Y-coordinate of the character */
    sf::Clock attackClock; /**< Clock to track attack cooldown */
    sf::Time attackCooldown = sf::seconds(0.5); /**< Cooldown time for attack */

public:
    int baseDamage = 15; /**< Base damage of the character */
    float baseLight = 500; /**< Base light radius of the character */
    int baseArmorPoints = 20; /**< Base armor points of the character */

    int hp = 100; /**< Hit points of the character */
    int armorPoints = 0; /**< Armor points of the character */
    int damage = baseDamage; /**< Current damage of the character */
    float light = baseLight; /**< Current light radius of the character */

    std::unique_ptr<Item> lantern = nullptr; /**< Pointer to equipped lantern item */
    std::unique_ptr<Item> armor = nullptr; /**< Pointer to equipped armor item */
    std::unique_ptr<Item> sword = nullptr; /**< Pointer to equipped sword item */

    /**
     * @brief Constructor for the GameCharacter class.
     * @param gameWidth Width of the game window
     * @param gameLength Length of the game window
     * @param charWidth Width of the character window
     * @param charLength Length of the character window
     * @param itemSet Path to the item set
     */
    GameCharacter(int gameWidth, int gameLength, int charWidth, int charLength, const std::string& itemSet);

    /**
     * @brief Equip an item to the character.
     * @param item Pointer to the item to be equipped
     */
    void equipItem(std::unique_ptr<Item>&& item);

    /**
     * @brief Take damage from an attack.
     * @param damage Amount of damage to take
     */
    void takeDamage(int damage);

    /**
     * @brief Check if the character can perform an attack.
     * @return True if the character can attack, otherwise false
     */
    bool canAttack();

    /**
     * @brief Set the armor points of the character.
     */
    void setArmorPoints();

    /**
     * @brief Set the light radius of the character.
     */
    void setLight();

    /**
     * @brief Set the damage of the character.
     */
    void setDamage();

    /**
     * @brief Set the sizes of the game and character windows.
     * @param newScreenWidth Width of the game window
     * @param newScreenLength Length of the game window
     * @param newCharWidth Width of the character window
     * @param newCharLength Length of the character window
     */
    void setGameSizes(int newScreenWidth, int newScreenLength, int newCharWidth, int newCharLength);

    /**
     * @brief Attack an enemy in the dungeon.
     * @param targetX X-coordinate of the target enemy
     * @param targetY Y-coordinate of the target enemy
     * @param dungeon Reference to the dungeon object
     */
    void attack(int targetX, int targetY, Dungeon& dungeon);

    /**
     * @brief Display the inventory of the character.
     * @param window Reference to the game window
     */
    void DisplayInventory(sf::RenderWindow& window);

};

#endif // GAMECHARACTER_H
