#ifndef ASTAR_H
#define ASTAR_H

#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
#include "Enemy.h"

class Dungeon;

/**
 * @struct Node
 * @brief Represents a node in the A* algorithm.
 */
struct Node {
    int x, y; /**< Coordinates */
    int g;    /**< Cost from start */
    int h;    /**< Heuristic cost to goal */
    int f;    /**< Total estimated cost */

    /**
     * @brief Constructor for the Node struct.
     * @param _x X-coordinate
     * @param _y Y-coordinate
     * @param _g Cost from start
     * @param _h Heuristic cost to goal
     */
    Node(int _x, int _y, int _g, int _h) : x(_x), y(_y), g(_g), h(_h), f(_g + _h) {}

    /**
     * @brief Overloading comparison operator for priority queue.
     * @param other Another Node to compare with
     * @return True if the current node's total estimated cost is greater than the other node's
     */
    bool operator<(const Node& other) const {
        return f > other.f; /**< For min heap */
    }
};

/**
 * @class AStar
 * @brief Represents the A* pathfinding algorithm.
 */
class AStar {
private:
    Dungeon& dungeon; /**< Reference to Dungeon object */

    /**
     * @brief Calculate the Manhattan distance heuristic.
     * @param x Current node's X-coordinate
     * @param y Current node's Y-coordinate
     * @param goal_x Goal node's X-coordinate
     * @param goal_y Goal node's Y-coordinate
     * @return Heuristic cost
     */
    int heuristic(int x, int y, int goal_x, int goal_y);

    /**
     * @brief Get neighboring nodes of a given node.
     * @param node The node to get neighbors for
     * @param goal_x Goal node's X-coordinate
     * @param goal_y Goal node's Y-coordinate
     * @return Vector of neighboring nodes
     */
    std::vector<Node> getNeighbors(const Node& node, int goal_x, int goal_y);

public:
    /**
     * @brief Constructor for the AStar class.
     * @param dungeon Reference to the Dungeon object
     */
    AStar(Dungeon& dungeon);

    /**
     * @brief Find the path from start to goal using the A* algorithm.
     * @param start_x Starting X-coordinate
     * @param start_y Starting Y-coordinate
     * @param goal_x Goal X-coordinate
     * @param goal_y Goal Y-coordinate
     * @return Vector of coordinates representing the path
     */
    std::vector<std::pair<int, int>> findPath(int start_x, int start_y, int goal_x, int goal_y);
};

#endif // ASTAR_H
