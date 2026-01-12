#pragma once

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib> // For rand() and srand()
#include <ctime>   // For time()
#include <fstream>
#include "Dungeon.h"

/**
 * @class Room
 * @brief Represents a room in the dungeon.
 */
class Room {
protected:
    int startX, endX, startY, endY; /**< Coordinates of the room */

    int GetWidth() const; /**< Get the width of the room */
    int GetHeight() const; /**< Get the height of the room */

public:
    /**
     * @brief Constructor for the Room class.
     * @param startX Starting X-coordinate of the room
     * @param startY Starting Y-coordinate of the room
     * @param endX Ending X-coordinate of the room
     * @param endY Ending Y-coordinate of the room
     */
    Room(int startX, int startY, int endX, int endY);

    int GetLeft() const; /**< Get the left boundary of the room */
    int GetRight() const; /**< Get the right boundary of the room */
    int GetTop() const; /**< Get the top boundary of the room */
    int GetBottom() const; /**< Get the bottom boundary of the room */

    /**
     * @brief Draw the room on the map.
     * @param map Reference to the map matrix
     */
    virtual void Draw(std::vector<std::vector<int>>& map);

    /**
     * @brief Add enemies to the room.
     * @param map Reference to the map matrix
     */
    virtual void AddEnemy(std::vector<std::vector<int>>& map);
};

/**
 * @class BinaryRoom
 * @brief Represents a binary room in the dungeon.
 */
class BinaryRoom : public Room {
private:
    static const int minWidth; /**< Minimum width of the room */
    static const int maxWidth; /**< Maximum width of the room */
    static const int minHeight; /**< Minimum height of the room */
    static const int maxHeight; /**< Maximum height of the room */

    static const int trimTiles; /**< Number of tiles to trim */
    static const int corridorMargin; /**< Margin for corridors */
    static const int minCorridorThickness; /**< Minimum thickness of corridors */
    static const int maxCorridorThickness; /**< Maximum thickness of corridors */

    bool horizontalSplit; /**< Flag indicating horizontal split */
    bool verticalSplit; /**< Flag indicating vertical split */

    BinaryRoom* firstRoom; /**< Pointer to the first room */
    BinaryRoom* secondRoom; /**< Pointer to the second room */

    void VerticalSplit(); /**< Perform vertical split */
    void HorizontalSplit(); /**< Perform horizontal split */

    std::vector<int> GetRightConnections(); /**< Get right connections */
    std::vector<int> GetTopConnections(); /**< Get top connections */
    std::vector<int> GetLeftConnections(); /**< Get left connections */
    std::vector<int> GetBottomConnections(); /**< Get bottom connections */
    std::vector<std::pair<int, int>> GetIntersectionGroups(const std::vector<int>& points); /**< Get intersection groups */
    void CreateCorridor(int startX, int startY, int endX, int endY, std::vector<std::vector<int>>& map); /**< Create a corridor */

public:
    /**
     * @brief Constructor for the BinaryRoom class.
     * @param left Left boundary of the room
     * @param right Right boundary of the room
     * @param top Top boundary of the room
     * @param bottom Bottom boundary of the room
     */
    BinaryRoom(int left, int right, int top, int bottom);

    bool IsLeaf() const; /**< Check if the room is a leaf */
    void Split(); /**< Split the room */
    void Draw(std::vector<std::vector<int>>& map) override; /**< Draw the room */
    void Trim(); /**< Trim the room */
    void AddCorridors(std::vector<std::vector<int>>& map); /**< Add corridors to the room */
};

/**
 * @class DungeonGenerator
 * @brief Generates a dungeon map.
 */
class DungeonGenerator {
private:
    /**
     * @struct Node
     * @brief Represents a node in the A* algorithm.
     */
    struct Node {
        int x, y, g, h; /**< Coordinates, cost, and heuristic */
        Node(int x, int y, int g, int h) : x(x), y(y), g(g), h(h) {} /**< Constructor */
        bool operator<(const Node& other) const {
            return g + h > other.g + other.h; /**< Comparison operator for priority queue */
        }
    };

    int roomSize; /**< Size of the dungeon */
    std::vector<std::vector<int>> map; /**< Map matrix */

    std::pair<std::pair<int, int>, std::pair<int, int>> findFarthestOnes(); /**< Find farthest ones */
    bool isSurroundedByOnes(int x, int y) const; /**< Check if surrounded by ones */
    size_t calculateDistance(int i, int j, int x, int y) const; /**< Calculate distance */
    int heuristic(int x, int y, int goal_x, int goal_y) const; /**< Heuristic function */
    std::vector<Node> getNeighbors(const Node& node, int goal_x, int goal_y) const; /**< Get neighboring nodes */
    std::vector<std::pair<int, int>> findPath(int start_x, int start_y, int goal_x, int goal_y) const; /**< Find path */

    /**
     * @brief Save the dungeon map to a file.
     * @param filenamName e of the file to save
     */
    void saveToFile(const std::string& filename);

public:
    /**
     * @brief Constructor for the DungeonGenerator class.
     * @param size Size of the dungeon
     */
    DungeonGenerator(int size);

    /**
     * @brief Generate the dungeon map.
     */
    void generate(const std::string& levelFilename, const std::string& playerFilename, const std::string& enemyFilename);
};

