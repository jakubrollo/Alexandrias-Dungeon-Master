#include "DungeonGenerator.h"

// Room methods
int Room::GetWidth() const {
    return endX - startX + 1;
}

int Room::GetHeight() const {
    return endY - startY + 1;
}

Room::Room(int startX, int startY, int endX, int endY) : startX(startX), startY(startY), endX(endX), endY(endY) {}

int Room::GetLeft() const { return startX; }
int Room::GetRight() const { return endX; }
int Room::GetTop() const { return startY; }
int Room::GetBottom() const { return endY; }

void Room::Draw(std::vector<std::vector<int>>& map) {
    for (int x = startX; x <= endX; ++x) {
        for (int y = startY; y <= endY; ++y) {
            map[y][x] = 1; // Mark the room area with ones
        }
    }
}

void Room::AddEnemy(std::vector<std::vector<int>>& map) {
    int enemyCount = 0;
    int maxEnemyCount = 3; // Maximum number of enemies per room

    // Determine the number of enemies to spawn based on probabilities
    int roll = rand() % 100 + 1; // Random number between 1 and 100
    if (roll <= 5)
        enemyCount = 0; 
    else if (roll <= 55)
        enemyCount = 1; 
    else if (roll <= 75)
        enemyCount = 2;
    else if (roll <= 80)
        enemyCount = 3;

    std::ofstream enemyFile("enemies.txt", std::ios_base::app);
    if (!enemyFile.is_open()) {
        std::cerr << "Error: Unable to open the enemy file for writing." << std::endl;
    }
    else {
        for (int i = 0; i < enemyCount; ++i) {
            int randomValue = rand() % 5;
            int enemyType;
            if (randomValue == 4) {
                enemyType = 1; // ShapeShifter
            }
            else {
                enemyType = 0; // Skeleton
            }
            int enemyX = startX + (rand() % (GetWidth())); // Random X coordinate within the room
            int enemyY = startY + (rand() % (GetHeight())); // Random Y coordinate within the room

            // Save enemy data
            enemyFile << enemyX << " " << enemyY << " " << (enemyType == 0 ? "Skeleton" : "ShapeShifter") << std::endl;
        }
        // Close the file after writing all enemy data
        enemyFile.close();
    }
}

// BinaryRoom static members
const int BinaryRoom::minWidth = 4;
const int BinaryRoom::maxWidth = 8;
const int BinaryRoom::minHeight = 4;
const int BinaryRoom::maxHeight = 8;

const int BinaryRoom::trimTiles = 1;
const int BinaryRoom::corridorMargin = 0;
const int BinaryRoom::minCorridorThickness = 1;
const int BinaryRoom::maxCorridorThickness = 2;

// BinaryRoom methods
BinaryRoom::BinaryRoom(int left, int right, int top, int bottom)
    : Room(left, right, top, bottom), horizontalSplit(false), verticalSplit(false), firstRoom(nullptr), secondRoom(nullptr) {
    if (GetHeight() < minHeight || GetWidth() < minWidth)
        std::cerr << "Small room" << std::endl;
}

bool BinaryRoom::IsLeaf() const {
    return !horizontalSplit && !verticalSplit;
}

void BinaryRoom::Split() {
    // Attempt random split
    int splitDir = rand() % 2; // 0 - vertical, 1 - horizontal
    if (splitDir == 0 && GetWidth() > 2 * minWidth) {
        VerticalSplit();
        return;
    }
    else if (splitDir == 1 && GetHeight() > 2 * minHeight) {
        HorizontalSplit();
        return;
    }

    // Force split if there's too much space
    if (GetWidth() > maxWidth) {
        VerticalSplit();
        return;
    }

    if (GetHeight() > maxHeight) {
        HorizontalSplit();
        return;
    }
}

void BinaryRoom::Draw(std::vector<std::vector<int>>& map) {
    if (IsLeaf()) {
        Room::AddEnemy(map);
        Room::Draw(map);
    }
    else {
        firstRoom->Draw(map);
        secondRoom->Draw(map);
    }
}

void BinaryRoom::Trim() {
    startX += trimTiles;
    endX -= trimTiles;
    startY += trimTiles;
    endY -= trimTiles;

    if (firstRoom != nullptr) {
        firstRoom->Trim();
    }
    if (secondRoom != nullptr) {
        secondRoom->Trim();
    }
}

void BinaryRoom::AddCorridors(std::vector<std::vector<int>>& map) {
    if (IsLeaf())
        return;

    if (firstRoom != nullptr) {
        firstRoom->AddCorridors(map);
    }
    if (secondRoom != nullptr) {
        secondRoom->AddCorridors(map);
    }

    if (firstRoom != nullptr && secondRoom != nullptr) {
        if (verticalSplit) {
            // Connect sibling nodes horizontally
            std::vector<int> leftConnections = firstRoom->GetRightConnections();
            std::vector<int> rightConnections = secondRoom->GetLeftConnections();
            std::vector<int> positions;
            for (auto l : leftConnections) {
                for (auto r : rightConnections) {
                    if (l == r) {
                        positions.push_back(l);
                        break;
                    }
                }
            }

            std::vector<std::pair<int, int>> groups = GetIntersectionGroups(positions);

            if (!groups.empty()) {
                auto& group = groups[rand() % groups.size()];
                CreateCorridor(firstRoom->GetRight() + 1, group.first, secondRoom->GetLeft() - 1, group.second, map);
            }
        }
        else {
            // Connect sibling nodes vertically
            std::vector<int> topConnections = firstRoom->GetBottomConnections();
            std::vector<int> bottomConnections = secondRoom->GetTopConnections();
            std::vector<int> positions;
            for (auto b : bottomConnections) {
                for (auto t : topConnections) {
                    if (b == t) {
                        positions.push_back(b);
                        break;
                    }
                }
            }

            std::vector<std::pair<int, int>> groups = GetIntersectionGroups(positions);

            if (!groups.empty()) {
                auto& group = groups[rand() % groups.size()];
                CreateCorridor(group.first, firstRoom->GetBottom() + 1, group.second, secondRoom->GetTop() - 1, map);
            }
        }
    }
}

void BinaryRoom::VerticalSplit() {
    int split = startX + rand() % (GetWidth() - 2 * minWidth) + minWidth;
    firstRoom = new BinaryRoom(startX, startY, split - 1, endY);
    secondRoom = new BinaryRoom(split, startY, endX, endY);
    verticalSplit = true;
    firstRoom->Split();
    secondRoom->Split();
}

void BinaryRoom::HorizontalSplit() {
    int split = startY + rand() % (GetHeight() - 2 * minHeight) + minHeight;
    firstRoom = new BinaryRoom(startX, startY, endX, split - 1);
    secondRoom = new BinaryRoom(startX, split, endX, endY);
    horizontalSplit = true;
    firstRoom->Split();
    secondRoom->Split();
}

std::vector<int> BinaryRoom::GetRightConnections() {
    std::vector<int> connections;
    if (!IsLeaf()) {
        if (secondRoom != nullptr) {
            auto foundConnections = secondRoom->GetRightConnections();
            std::copy(foundConnections.begin(), foundConnections.end(), std::back_inserter(connections));
        }
        if (horizontalSplit && firstRoom != nullptr) {
            auto foundConnections = firstRoom->GetRightConnections();
            std::copy(foundConnections.begin(), foundConnections.end(), std::back_inserter(connections));
        }
    }
    else {
        for (int y = startY + corridorMargin; y <= endY - corridorMargin; y++) {
            connections.push_back(y);
        }
    }
    return connections;
}

std::vector<int> BinaryRoom::GetTopConnections() {
    std::vector<int> connections;
    if (!IsLeaf()) {
        if (firstRoom != nullptr) {
            auto foundConnections = firstRoom->GetTopConnections();
            std::copy(foundConnections.begin(), foundConnections.end(), std::back_inserter(connections));
        }
        if (verticalSplit && secondRoom != nullptr) {
            auto foundConnections = secondRoom->GetTopConnections();
            std::copy(foundConnections.begin(), foundConnections.end(), std::back_inserter(connections));
        }
    }
    else {
        for (int x = startX + corridorMargin; x <= endX - corridorMargin; x++) {
            connections.push_back(x);
        }
    }
    return connections;
}

std::vector<int> BinaryRoom::GetLeftConnections() {
    std::vector<int> connections;
    if (!IsLeaf()) {
        if (firstRoom != nullptr) {
            auto foundConnections = firstRoom->GetLeftConnections();
            std::copy(foundConnections.begin(), foundConnections.end(), std::back_inserter(connections));
        }
        if (horizontalSplit && secondRoom != nullptr) {
            auto foundConnections = secondRoom->GetLeftConnections();
            std::copy(foundConnections.begin(), foundConnections.end(), std::back_inserter(connections));
        }
    }
    else {
        for (int y = startY + corridorMargin; y <= endY - corridorMargin; y++) {
            connections.push_back(y);
        }
    }
    return connections;
}

std::vector<int> BinaryRoom::GetBottomConnections() {
    std::vector<int> connections;
    if (!IsLeaf()) {
        if (secondRoom != nullptr) {
            auto foundConnections = secondRoom->GetBottomConnections();
            std::copy(foundConnections.begin(), foundConnections.end(), std::back_inserter(connections));
        }
        if (verticalSplit && firstRoom != nullptr) {
            auto foundConnections = firstRoom->GetBottomConnections();
            std::copy(foundConnections.begin(), foundConnections.end(), std::back_inserter(connections));
        }
    }
    else {
        for (int x = startX + corridorMargin; x <= endX - corridorMargin; x++) {
            connections.push_back(x);
        }
    }
    return connections;
}

std::vector<std::pair<int, int>> BinaryRoom::GetIntersectionGroups(const std::vector<int>& points) {
    std::vector<std::pair<int, int>> groups;

    bool firstTime = true;
    std::pair<int, int> currentGroup;
    for (size_t i = 0; i < points.size(); ++i) {
        int num = points[i];

        if (firstTime || points[i - 1] != points[i] - 1) {
            if (!firstTime) {
                groups.push_back(currentGroup);
            }

            firstTime = false;
            currentGroup.first = num;
            currentGroup.second = num;
        }
        else {
            currentGroup.second += 1;
        }
    }

    if (!firstTime)
        groups.push_back(currentGroup);

    // Filter groups based on minCorridorThickness
    groups.erase(std::remove_if(groups.begin(), groups.end(), [](const std::pair<int, int>& group) {
        return group.second - group.first < minCorridorThickness - 1;
        }), groups.end());

    return groups;
}

void BinaryRoom::CreateCorridor(int startX, int startY, int endX, int endY, std::vector<std::vector<int>>& map) {
    int corridorSizeX = (endX - startX) + 1;
    int corridorSizeY = (endY - startY) + 1;

    // Limit the corridor size
    if (corridorSizeX > maxCorridorThickness) {
        corridorSizeX = maxCorridorThickness;
        endX = startX + maxCorridorThickness - 1;
    }
    if (corridorSizeY > maxCorridorThickness) {
        corridorSizeY = maxCorridorThickness;
        endY = startY + maxCorridorThickness - 1;
    }

    for (int x = startX; x <= endX; ++x) {
        for (int y = startY; y <= endY; ++y) {
            map[y][x] = 1;
        }
    }
}

DungeonGenerator::DungeonGenerator(int size)
    : roomSize(size), map(size + 1, std::vector<int>(size + 1)) {}

void DungeonGenerator::generate(const std::string& levelFilename, const std::string& playerFilename, const std::string& enemyFilename) {
    std::ofstream clearFile(enemyFilename, std::ios::out | std::ios::trunc);
    clearFile.close();

    srand(static_cast<unsigned int>(time(nullptr)));

    BinaryRoom rootRoom(0, 0, roomSize, roomSize);
    rootRoom.Split();

    map = std::vector<std::vector<int>>(roomSize + 1, std::vector<int>(roomSize + 1));

    rootRoom.Trim();
    rootRoom.AddCorridors(map);
    rootRoom.Draw(map);

    auto farthestPoints = findFarthestOnes();

    std::ofstream playerFile(playerFilename);
    playerFile << farthestPoints.first.first << " " << farthestPoints.first.second << " Player";
    playerFile.close();

    map[farthestPoints.second.second][farthestPoints.second.first] = 2;

    saveToFile(levelFilename);
}

void DungeonGenerator::saveToFile(const std::string& filename) {
    std::ofstream outputFile(filename);

    if (!outputFile.is_open()) {
        std::cerr << "Error: Unable to open the output file." << std::endl;
        return;
    }

    for (const auto& row : map) {
        for (int value : row) {
            outputFile << value;
        }
        outputFile << std::endl;
    }

    outputFile.close();
    std::cout << "Dungeon level saved to " << filename << std::endl;
}

std::pair<std::pair<int, int>, std::pair<int, int>> DungeonGenerator::findFarthestOnes() {
    std::pair<int, int> maxDistancePoints[2];
    double maxDistance = 0.0;

    for (size_t i = 0; i < map.size(); ++i) {
        for (size_t j = 0; j < map[i].size() / 2; ++j) {
            if (map[i][j] == 1 && isSurroundedByOnes(i, j)) {
                for (size_t x = 0; x < map.size(); ++x) {
                    for (size_t y = map.size() / 2; y < map[x].size(); ++y) {
                        if (map[x][y] == 1) {
                            double distance = calculateDistance(i, j, x, y);
                            if (distance > maxDistance) {
                                maxDistance = distance;
                                maxDistancePoints[0] = { static_cast<int>(i), static_cast<int>(j) };
                                maxDistancePoints[1] = { static_cast<int>(x), static_cast<int>(y) };
                            }
                        }
                    }
                }
            }
        }
    }

    return std::make_pair(maxDistancePoints[0], maxDistancePoints[1]);
}

bool DungeonGenerator::isSurroundedByOnes(int x, int y) const {
    int count = 0;
    if (map[y - 1][x] == 1) count++;
    if (map[y + 1][x] == 1) count++;
    if (map[y][x - 1] == 1) count++;
    if (map[y][x + 1] == 1) count++;
    return count >= 3;
}

size_t DungeonGenerator::calculateDistance(int i, int j, int x, int y) const {
    auto path = findPath(i, j, x, y);
    return path.size();
}

int DungeonGenerator::heuristic(int x, int y, int goal_x, int goal_y) const {
    return abs(x - goal_x) + abs(y - goal_y);
}

std::vector<DungeonGenerator::Node> DungeonGenerator::getNeighbors(const Node& node, int goal_x, int goal_y) const {
    std::vector<Node> neighbors;
    int dx[] = { -1, 1, 0, 0 };
    int dy[] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; ++i) {
        int new_x = node.x + dx[i];
        int new_y = node.y + dy[i];

        if (map[new_y][new_x] == 1) {
            int g = node.g + 1;
            int h = heuristic(new_x, new_y, goal_x, goal_y);
            neighbors.emplace_back(new_x, new_y, g, h);
        }
    }

    return neighbors;
}

std::vector<std::pair<int, int>> DungeonGenerator::findPath(int start_x, int start_y, int goal_x, int goal_y) const {
    std::priority_queue<Node> open_set;
    std::vector<std::vector<bool>> visited(map.size(), std::vector<bool>(map[0].size(), false));
    std::vector<std::vector<std::pair<int, int>>> came_from(map.size(), std::vector<std::pair<int, int>>(map[0].size(), { -1, -1 }));

    open_set.emplace(start_x, start_y, 0, heuristic(start_x, start_y, goal_x, goal_y));

    while (!open_set.empty()) {
        Node current = open_set.top();
        open_set.pop();

        if (current.x == goal_x && current.y == goal_y) {
            std::vector<std::pair<int, int>> path;
            while (current.x != start_x || current.y != start_y) {
                path.emplace_back(current.x, current.y);
                current = { came_from[current.x][current.y].first, came_from[current.x][current.y].second, 0, 0 };
            }
            path.emplace_back(start_x, start_y);
            std::reverse(path.begin(), path.end());
            return path;
        }

        if (visited[current.x][current.y])
            continue;

        visited[current.x][current.y] = true;

        std::vector<Node> neighbors = getNeighbors(current, goal_x, goal_y);
        for (const auto& neighbor : neighbors) {
            if (!visited[neighbor.x][neighbor.y]) {
                open_set.push(neighbor);
                came_from[neighbor.x][neighbor.y] = { current.x, current.y };
            }
        }
    }

    return {};
}
