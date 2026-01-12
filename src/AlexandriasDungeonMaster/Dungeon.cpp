#include "Dungeon.h"

Dungeon::Dungeon(int width, int height, GameCharacter& givenPlayer, sf::Vector2u givenTileSize, std::vector<int>& walkable_tiles)
    : viewWidth(width), viewHeight(height), player(givenPlayer), tileSize(givenTileSize), walkableTiles(walkable_tiles), astar(*this) {}

// Parts of code from https://www.sfml-dev.org/tutorials/2.4/graphics-vertex-array.php#example-tile-map
bool Dungeon::load(const std::string& tileset, const std::string& levelName, const std::string& enemySet, const std::string& enemiesFile, const std::string& itemSet, const std::string& playerFile, int givenLevelNumber) {
    if (!shader.loadFromFile("vertex_shader.vert", "fragment_shader.frag")) {
        std::cerr << "Failed to load shaders." << std::endl;
        return false;
    }

    // load the tileset texture
    if (!m_tileset.loadFromFile(tileset))
        return false;
    if (!e_tileset.loadFromFile(enemySet))
        return false;
    if (!i_tileset.loadFromFile(itemSet))
        return false;

    level = fileToMatrix(levelName);
    levelNumber = givenLevelNumber;
    loadEnemiesFromFile(enemiesFile);
    loadPlayerFromFile(playerFile);
    size_t height = level.size();
    size_t width = level[0].size();


    if (level.empty()) {
        std::cerr << "Failed to load level from file: " << levelName << std::endl;
        return false;
    }

    // resize the vertex array to fit the level size
    m_vertices.setPrimitiveType(sf::Quads);
    m_vertices.resize(width * height * 4);

    // populate the vertex array, with one quad per tile
    for (size_t i = 0; i < width; ++i)
        for (size_t j = 0; j < height; ++j)
        {
            // get the current tile number
            int tileNumber = level[j][i];

            // find its position in the tileset texture
            int tu = tileNumber % (m_tileset.getSize().x / tileSize.x);
            int tv = tileNumber / (m_tileset.getSize().x / tileSize.x);

            // Randomly rotate the tile
            int rotation = 0;
            if (tileNumber == 0)
                rotation = rand() % 4; // 0, 1, 2, or 3 (representing 0, 90, 180, or 270 degrees)

            // get a pointer to the current tile's quad
            sf::Vertex* quad = &m_vertices[(i + j * width) * 4];

            sf::Vector2f tileSize_float(static_cast<float>(tileSize.x), static_cast<float>(tileSize.y));

            // define its 4 corners
            quad[0].position = sf::Vector2f(i * tileSize_float.x, j * tileSize_float.y);
            quad[1].position = sf::Vector2f((i + 1) * tileSize_float.x, j * tileSize_float.y);
            quad[2].position = sf::Vector2f((i + 1) * tileSize_float.x, (j + 1) * tileSize_float.y);
            quad[3].position = sf::Vector2f(i * tileSize_float.x, (j + 1) * tileSize_float.y);

            // define its 4 texture coordinates
            switch (rotation) {
            case 0:
                quad[0].texCoords = sf::Vector2f(tu * tileSize_float.x, tv * tileSize_float.y);
                quad[1].texCoords = sf::Vector2f((tu + 1) * tileSize_float.x, tv * tileSize_float.y);
                quad[2].texCoords = sf::Vector2f((tu + 1) * tileSize_float.x, (tv + 1) * tileSize_float.y);
                quad[3].texCoords = sf::Vector2f(tu * tileSize_float.x, (tv + 1) * tileSize_float.y);
                break;
            case 1:
                quad[0].texCoords = sf::Vector2f((tu + 1) * (tileSize_float.x), tv * (tileSize_float.y));
                quad[1].texCoords = sf::Vector2f((tu + 1) * (tileSize_float.x), (tv + 1) * (tileSize_float.y));
                quad[2].texCoords = sf::Vector2f(tu * (tileSize_float.x), (tv + 1) * (tileSize_float.y));
                quad[3].texCoords = sf::Vector2f(tu * (tileSize_float.x), tv * (tileSize_float.y));
                break;
            case 2:
                quad[0].texCoords = sf::Vector2f((tu + 1) * tileSize_float.x, (tv + 1) * tileSize_float.y);
                quad[1].texCoords = sf::Vector2f(tu * tileSize_float.x, (tv + 1) * tileSize_float.y);
                quad[2].texCoords = sf::Vector2f(tu * tileSize_float.x, tv * tileSize_float.y);
                quad[3].texCoords = sf::Vector2f((tu + 1) * tileSize_float.x, tv * tileSize_float.y);
                break;
            case 3:
                quad[0].texCoords = sf::Vector2f(tu * tileSize_float.x, (tv + 1) * tileSize_float.y);
                quad[1].texCoords = sf::Vector2f(tu * tileSize_float.x, tv * tileSize_float.y);
                quad[2].texCoords = sf::Vector2f((tu + 1) * tileSize_float.x, tv * tileSize_float.y);
                quad[3].texCoords = sf::Vector2f((tu + 1) * tileSize_float.x, (tv + 1) * tileSize_float.y);
                break;
            }
        }

    return true;
}

std::vector<std::vector<int>> Dungeon::fileToMatrix(const std::string& filename) {
    std::ifstream file(filename);
    std::vector<std::vector<int>> matrix;

    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::vector<int> row;
            for (char c : line) {
                row.push_back(c - '0');
            }
            matrix.push_back(row);
        }

        file.close();
    }
    else {
        std::cerr << "Unable to open file " << filename << std::endl;
    }

    return matrix;
}

void Dungeon::loadPlayerFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
    }
    std::string line;
    std::getline(file, line);
    std::istringstream iss(line);
    int x, y, hp, armorPoints;
    float weaponModifier, armorModifier, lanternModifier;
    std::string type;
    if (!(iss >> x >> y >> type >> hp >> armorPoints >> weaponModifier >> armorModifier >> lanternModifier)) {
        std::cerr << "Error parsing modifiers for Player." << std::endl;
    }
    else if (type == "Player") {
        player.posX = x;
        player.posY = y;
        player.hp = hp;
        player.armorPoints = armorPoints;
        if (weaponModifier != 0) {
            player.equipItem(std::make_unique<Item>(ItemType::SWORD, static_cast<float>(weaponModifier)));
        }
        if (armorModifier != 0) {
            player.equipItem(std::make_unique<Item>(ItemType::ARMOR, static_cast<float>(armorModifier)));
        }
        if (lanternModifier != 0) {
            player.equipItem(std::make_unique<Item>(ItemType::LANTERN, static_cast<float>(lanternModifier)));
        }
    }
}


void Dungeon::loadEnemiesFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        int x, y; //hp;
        std::string type;
        if (!(iss >> x >> y >> type /*>> hp*/)) {
            std::cerr << "Error parsing line: " << line << std::endl;
            continue;
        }
        if (type == "ShapeShifter") {
            enemies.push_back(std::make_unique<ShapeShifter>(x, y, levelNumber));
        }
        else if (type == "Skeleton") {
            enemies.push_back(std::make_unique<Skeleton>(x, y, levelNumber));
        }
        else {
            std::cerr << "Unknown enemy type: " << type << std::endl;
        }
    }

    file.close();
}

bool Dungeon::pickItem(GameCharacter& player) {
    int playerX = player.posX;
    int playerY = player.posY;

    // Iterate through storage to find items at player's location
    for (auto it = items.begin(); it != items.end(); ) {
        if ((*it)->x == playerX && (*it)->y == playerY) {
            // Equip the item to the player
            player.equipItem(std::move(*it));

            // Erase the item from storage
            it = items.erase(it);
            return true;
        }
        else {
            ++it;
        }
    }
    return false;
}


sf::Shader& Dungeon::getShader() {
    return shader;
}

void Dungeon::updateShader() {
    shader.setUniform("hasTexture", true);
    shader.setUniform("screenSize", sf::Vector2f(static_cast<float>(viewWidth), static_cast<float>(viewHeight)));
    shader.setUniform("radius", player.light);
}

void Dungeon::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    auto [offsetX, offsetY] = calculateOffsets(states);

    // Adjust the view transform
    states.transform *= sf::Transform().translate(-offsetX, -offsetY);

    // Apply the tileset texture
    states.texture = &m_tileset;

    // Set up the view for the player
    sf::View normalView = target.getView();
    sf::View view = normalView;
    view.zoom(0.2f);
    target.setView(view);

    // Draw dungeon tiles
    target.draw(m_vertices, states);

    // Draw other entities
    drawItems(target, states);
    drawEnemies(target, states);
    drawPlayer(target, states);
    drawHPBars(target, states, offsetX, offsetY);

    target.setView(normalView);
}


std::pair<float, float> Dungeon::calculateOffsets(sf::RenderStates states) const {
    sf::Vector2f playerScreenPos = states.transform.transformPoint(static_cast<float>(player.posX * tileSize.x), static_cast<float>(player.posY * tileSize.y));

    // Get the position of the player
    float playerX = static_cast<float>(player.posX * tileSize.x);
    float playerY = static_cast<float>(player.posY * tileSize.y);

    // Calculate the offset to center the player
    float offsetX = playerX - viewWidth / 2 + tileSize.x / 2;
    float offsetY = playerY - viewHeight / 2 + tileSize.y / 2;

    return { offsetX, offsetY };
}


void Dungeon::drawPlayer(sf::RenderTarget& target, sf::RenderStates states) const {
    sf::RectangleShape playerRect(sf::Vector2f(static_cast<float>(tileSize.x), static_cast<float>(tileSize.y))); // Assuming player is a rectangle

    // Set the texture coordinates of the rectangle to the fourth texture in m_tileset
    sf::IntRect textureRect;
    if (!player.armor) {
        textureRect = sf::IntRect(4 * tileSize.x, 0, tileSize.x, tileSize.y); // Fourth texture in the row
    }
    else {
        textureRect = sf::IntRect(5 * tileSize.x, 0, tileSize.x, tileSize.y); // Fifth texture in the row
    }
    playerRect.setTexture(&m_tileset);
    playerRect.setTextureRect(textureRect);

    playerRect.setPosition(static_cast<float>(viewWidth / 2 - tileSize.x / 2), static_cast<float>(viewHeight / 2 - tileSize.y / 2)); // Place player in the center of the viewport
    target.draw(playerRect, states.shader);
}

void Dungeon::drawItems(sf::RenderTarget& target, sf::RenderStates states) const {
    for (const auto& item : items) {
        sf::Sprite itemSprite(i_tileset);
        int tu = static_cast<int>(item->type) * tileSize.x; // Calculate texture offset
        int tv = 0; // Assuming enemies are on the first row of the texture
        itemSprite.setTextureRect(sf::IntRect(tu, tv, tileSize.x, tileSize.y));
        itemSprite.setPosition(static_cast<float>(item->x * tileSize.x), static_cast<float>(item->y * tileSize.y));
        target.draw(itemSprite, states);
    }
}

void Dungeon::drawEnemies(sf::RenderTarget& target, sf::RenderStates states) const {
    for (const auto& enemy : enemies) {
        sf::Sprite enemySprite(e_tileset); // Create a sprite using the enemy texture
        int tu = enemy->textureOffset * tileSize.x; // Calculate texture offset
        int tv = 0; // Assuming enemies are on the first row of the texture
        enemySprite.setTextureRect(sf::IntRect(tu, tv, tileSize.x, tileSize.y));
        enemySprite.setPosition(static_cast<float>(enemy->x * tileSize.x), static_cast<float>(enemy->y * tileSize.y));
        target.draw(enemySprite, states);
    }
}

void Dungeon::drawHPBars(sf::RenderTarget& target, sf::RenderStates states, float offsetX, float offsetY) const {
    for (const auto& enemy : enemies) {
        // Create a black background for the HP bar that is one point bigger
        sf::RenderTexture hpBarTexture;
        hpBarTexture.create(tileSize.x, 4); // Size of the HP bar background

        // Draw the HP bar background to the texture
        sf::RectangleShape hpBarBackground(sf::Vector2f(static_cast<float>(tileSize.x), 4));
        hpBarBackground.setFillColor(sf::Color::Black);
        hpBarTexture.draw(hpBarBackground);

        // Calculate HP percentage
        float hpPercentage = std::max(0.0f, static_cast<float>(enemy->hp) / static_cast<float>(enemy->maxHp));

        // Draw the HP bar to the texture
        sf::RectangleShape hpBar(sf::Vector2f(static_cast<float>(tileSize.x * hpPercentage) - 1.5f, 2));
        hpBar.setFillColor(sf::Color::Red);
        hpBar.setPosition(1, 1); // Position inside the texture
        hpBarTexture.draw(hpBar);

        // We need to display the texture to actually draw onto it
        hpBarTexture.display();

        // Now we can create a sprite that uses the texture we just drew on
        sf::Sprite hpBarSprite(hpBarTexture.getTexture());

        // Set the position of the sprite to where you want it in the world
        hpBarSprite.setPosition(enemy->x * tileSize.x - offsetX, enemy->y * tileSize.y - 10 - offsetY);

        // Draw the sprite with the shader
        target.draw(hpBarSprite, states.shader);
    }
}

void Dungeon::update() {
    
    updateShader();

    for (auto& enemyPtr : enemies) {
        if (isPlayerWithinRadius(enemyPtr->x, enemyPtr->y, 5)) {
            handlePathfinding(enemyPtr);
        }
        else {
            enemyPtr->resetMoveRadiusTime();
            enemyPtr->move();
        }

        if (isPlayerWithinRadius(enemyPtr->x, enemyPtr->y, 1)) {
            handleAttack(enemyPtr);
        }
        else {
            enemyPtr->resetAttackRadiusTime();
            enemyPtr->move();
        }
    }
}

// Function to check if player is within a certain radius from an enemy
bool Dungeon::isPlayerWithinRadius(int enemyX, int enemyY, int radius) const {
    int dx = player.posX - enemyX;
    int dy = player.posY - enemyY;
    return dx * dx + dy * dy <= radius * radius;
}

void Dungeon::handlePathfinding(std::unique_ptr<Enemy>& enemyPtr) {
    if (enemyPtr->enterMoveRadiusTime == std::chrono::steady_clock::time_point{}) {
        enemyPtr->enterMoveRadiusTime = std::chrono::steady_clock::now();
    }
    else if (enemyPtr->isTimeToMove()) {
        std::vector<std::pair<int, int>> path = astar.findPath(enemyPtr->x, enemyPtr->y, player.posX, player.posY);
        if (path.size() > 2) {
            enemyPtr->move(path[1].first, path[1].second);
        }
        enemyPtr->resetMoveRadiusTime();
    }
}

void Dungeon::handleAttack(std::unique_ptr<Enemy>& enemyPtr) const {
    if (enemyPtr->enterAttackRadiusTime == std::chrono::steady_clock::time_point{}) {
        enemyPtr->enterAttackRadiusTime = std::chrono::steady_clock::now();
    }
    else if (enemyPtr->isTimeToAttack()) {
        enemyPtr->attack(player);
        enemyPtr->resetAttackRadiusTime();
    }
}

// Function to check if a coordinate is walkable
bool Dungeon::isWalkable(int x, int y) const {
    if (x < 0 || y < 0 || x >= level.size() || y >= level[0].size())
        return false; // Out of dungeon.level bounds
    int tile = level[y][x];
    return std::find(walkableTiles.begin(), walkableTiles.end(), tile) != walkableTiles.end();
}

bool Dungeon::isExit(int x, int y) const {
    return level[y][x] == 2;
}

// Function to check if there is no enemy at the given location
bool Dungeon::isNotEnemyAt(int x, int y) const {
    for (const auto& enemyPtr : enemies) {
        if (enemyPtr->x == x && enemyPtr->y == y) {
            return false; // Enemy found at the given location
        }
    }
    return true; // No enemy found at the given location
}

// Function to damage an enemy at the given location
bool Dungeon::damageEnemy(int x, int y, int damage) {
    for (auto enemy = enemies.begin(); enemy != enemies.end(); ++enemy) {
        if ((*enemy)->x == x && (*enemy)->y == y) {
            (*enemy)->hp -= damage;
            if ((*enemy)->hp <= 0) {
                auto item = (*enemy)->die();
                if (item != nullptr) {
                    item->x = (*enemy)->x;
                    item->y = (*enemy)->y;
                    items.push_back(std::move(item));
                    //std::cout << static_cast<int>(items.back()->type);
                }
                enemies.erase(enemy); // Remove the enemy from the list
            }
            return true; // Enemy found at the given location
        }
    }
    return false; // No enemy found at the given location
}


// Setter for game window size
void Dungeon::setSizes(int newScreenWidth, int newScreenLength) {
    viewWidth = newScreenWidth;
    viewHeight = newScreenLength;
}
