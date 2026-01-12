#ifndef DUNGEON_H
#define DUNGEON_H

#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <sstream>
#include <memory>
#include "GameCharacter.h"
#include "Enemy.h"
#include "Constants.h"
#include "Astar.h"

class GameCharacter;
class Enemy;

/**
 * @class Dungeon
 * @brief Represents the dungeon environment where the game takes place.
 */
class Dungeon : public sf::Drawable, public sf::Transformable
{
    friend class AStar; /**< Friend class for A* pathfinding algorithm */
    AStar astar; /**< A* pathfinding algorithm instance */
private:
    GameCharacter& player; /**< Reference to the player character */
    std::vector<std::unique_ptr<Enemy>> enemies; /**< Collection of enemies present in the dungeon 
                                                  * (Should be probably changed to matrix
                                                  * to locate the enemies more efficiently.)
                                                  */ 
    std::vector<std::unique_ptr<Item>> items; /**< Collection of items present in the dungeon */
    std::vector<std::vector<int>> level; /**< Representation of the dungeon's layout */
    std::vector<int>& walkableTiles; /**< Reference to the walkable tiles */
    sf::Vector2u tileSize; /**< Size of each tile */

    sf::VertexArray m_vertices; /**< Vertex array for rendering */
    sf::Texture m_tileset; /**< Texture for tiles */
    sf::Texture e_tileset; /**< Texture for enemies */
    sf::Texture i_tileset; /**< Texture for items */

    sf::Shader shader;

    /**
     * @brief Draw function for rendering the dungeon.
     * @param target Render target
     * @param states Render states
     */
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;

    void drawPlayer(sf::RenderTarget& target, sf::RenderStates states) const;
    void drawItems(sf::RenderTarget& target, sf::RenderStates states) const;
    void drawEnemies(sf::RenderTarget& target, sf::RenderStates states) const;
    void drawHPBars(sf::RenderTarget& target, sf::RenderStates states, float offsetX, float offsetY) const;

    // Additional helper function to calculate player screen position and offsets
    std::pair<float, float> calculateOffsets(sf::RenderStates states) const;

    void handlePathfinding(std::unique_ptr<Enemy>& enemyPtr);
    void handleAttack(std::unique_ptr<Enemy>& enemyPtr) const;

    /**
    * @brief Checks if the player is within a certain radius from an enemy.
    * @param enemyX X-coordinate of the enemy
    * @param enemyY Y-coordinate of the enemy
    * @param radius Radius to check
    * @return True if the player is within the radius, otherwise false
    */
    bool isPlayerWithinRadius(int enemyX, int enemyY, int radius) const;

    /**
     * @brief Converts a file to a matrix representation.
     * @param filename Name of the file to convert
     * @return Matrix representation of the file content
     */
    std::vector<std::vector<int>> fileToMatrix(const std::string& filename);

    /**
 * @brief Loads enemies from a file.
 * @param filename Name of the file containing enemies
 */
    void loadEnemiesFromFile(const std::string& filename);

    /**
     * @brief Loads player character from a file.
     * @param filename Name of the file containing player character information
     */
    void loadPlayerFromFile(const std::string& filename);

    void updateShader();

public:
    int viewWidth; /**< Width of the visible area */
    int viewHeight; /**< Height of the visible area */
    int levelNumber = 0; /**< Number of the current level */

    /**
     * @brief Constructor for Dungeon class.
     * @param width Width of the dungeon
     * @param height Height of the dungeon
     * @param givenPlayer Reference to the player character
     * @param givenTileSize Size of each tile
     * @param walkable_tiles Reference to the walkable tiles
     */
    Dungeon(int width, int height, GameCharacter& givenPlayer, sf::Vector2u givenTileSize, std::vector<int>& walkable_tiles);

    sf::Shader& getShader();

    /**
     * @brief Loads the dungeon environment from files.
     * @param tileset Path to the tileset image file
     * @param levelName Name of the level file
     * @param enemySet Path to the enemy set image file
     * @param enemiesFile Name of the enemies file
     * @param itemSet Path to the item set image file
     * @param playerFile Name of the player file
     * @param givenLevelNumber Number of the level to load
     * @return True if loading is successful, otherwise false
     */
    bool load(const std::string& tileset, const std::string& levelName, const std::string& enemySet, const std::string& enemiesFile, const std::string& itemSet, const std::string& playerFile, int givenLevelNumber);

    /**
     * @brief Updates the dungeon environment.
     */
    void update();

    /**
     * @brief Sets the sizes of the dungeon.
     * @param newScreenWidth New screen width
     * @param newScreenLength New screen length
     */
    void setSizes(int newScreenWidth, int newScreenLength);

    /**
     * @brief Checks if a tile is walkable.
     * @param x X-coordinate of the tile
     * @param y Y-coordinate of the tile
     * @return True if the tile is walkable, otherwise false
     */
    bool isWalkable(int x, int y) const;

    /**
     * @brief Checks if there is no enemy at a specific tile.
     * @param x X-coordinate of the tile
     * @param y Y-coordinate of the tile
     * @return True if there is no enemy, otherwise false
     */
    bool isNotEnemyAt(int x, int y) const;

    /**
     * @brief Damages an enemy at a specific tile.
     * @param x X-coordinate of the tile
     * @param y Y-coordinate of the tile
     * @param damage Amount of damage to inflict
     * @return True if an enemy was damaged, otherwise false
     */
    bool damageEnemy(int x, int y, int damage);


    /**
     * @brief Picks up an item for the player character based on the player's location.
     * @param player Reference to the player character
     * @return True if an item was picked up, otherwise false
     */
    bool pickItem(GameCharacter& player);

    /**
     * @brief Checks if a tile is an exit tile.
     * @param x X-coordinate of the tile
     * @param y Y-coordinate of the tile
     * @return True if the tile is an exit, otherwise false
     */
    bool isExit(int x, int y) const;
};

#endif // DUNGEON_H
