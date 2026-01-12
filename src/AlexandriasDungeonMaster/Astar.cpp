#include "Astar.h"
#include "Dungeon.h"

AStar::AStar(Dungeon& dungeon) : dungeon(dungeon) {}


// Function to calculate Manhattan distance heuristic
int AStar::heuristic(int x, int y, int goal_x, int goal_y) {
    return abs(x - goal_x) + abs(y - goal_y);
}

// Function to get neighbors of a node
std::vector<Node> AStar::getNeighbors(const Node& node, int goal_x, int goal_y) {
    std::vector<Node> neighbors;
    // Possible movement directions (up, down, left, right)
    int dx[] = { -1, 1, 0, 0 };
    int dy[] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; ++i) {
        int new_x = node.x + dx[i];
        int new_y = node.y + dy[i];

        if (dungeon.isWalkable(new_x, new_y) && dungeon.isNotEnemyAt(new_x, new_y)) {
            int g = node.g + 1; // Assuming uniform cost for movement
            int h = heuristic(new_x, new_y, goal_x, goal_y);
            neighbors.emplace_back(new_x, new_y, g, h);
        }
    }

    return neighbors;
}

// A* algorithm
std::vector<std::pair<int, int>> AStar::findPath(int start_x, int start_y, int goal_x, int goal_y) {
    std::priority_queue<Node> open_set;
    std::vector<std::vector<bool>> visited(dungeon.level.size(), std::vector<bool>(dungeon.level[0].size(), false));
    std::vector<std::vector<std::pair<int, int>>> came_from(dungeon.level.size(), std::vector<std::pair<int, int>>(dungeon.level[0].size(), { -1, -1 }));

    open_set.emplace(start_x, start_y, 0, heuristic(start_x, start_y, goal_x, goal_y));

    while (!open_set.empty()) {
        Node current = open_set.top();
        open_set.pop();

        if (current.x == goal_x && current.y == goal_y) {
            // Reconstruct path
            std::vector<std::pair<int, int>> path;
            while (current.x != start_x || current.y != start_y) {
                path.emplace_back(current.x, current.y);
                current = { came_from[current.x][current.y].first, came_from[current.x][current.y].second, 0, 0 };
            }
            path.emplace_back(start_x, start_y); // Add start node
            reverse(path.begin(), path.end());
            return path;
        }

        if (visited[current.x][current.y])
            continue;

        visited[current.x][current.y] = true;

        // Get neighbors of current node
        std::vector<Node> neighbors = getNeighbors(current, goal_x, goal_y);
        for (const auto& neighbor : neighbors) {
            if (!visited[neighbor.x][neighbor.y]) {
                open_set.push(neighbor);
                came_from[neighbor.x][neighbor.y] = { current.x, current.y };
            }
        }
    }

    // If no path found
    return {};
}
