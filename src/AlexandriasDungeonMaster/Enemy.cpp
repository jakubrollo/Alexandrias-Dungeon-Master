#include "Enemy.h"
#include "GameCharacter.h" // Include the full definition of GameCharacter

// Enemy Constructor
Enemy::Enemy(int posX, int posY, const std::string& enemyType, int textureOffset, int damage, size_t attackCD, size_t moveCD, int level, int givenHp)
    : x(posX), y(posY), type(enemyType), textureOffset(textureOffset), damage(damage), attackCooldown(attackCD), moveCooldown(moveCD), level(level), hp(givenHp), maxHp(givenHp) {}

void Enemy::resetAttackRadiusTime() {
    enterAttackRadiusTime = std::chrono::steady_clock::time_point{};
}

void Enemy::resetMoveRadiusTime() {
    enterMoveRadiusTime = std::chrono::steady_clock::time_point{};
}
bool Enemy::isTimeToAttack() const {
    auto currentTime = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - enterAttackRadiusTime);
    return duration.count() >= static_cast<long long>(attackCooldown);
}

bool Enemy::isTimeToMove() const {
    auto currentTime = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - enterMoveRadiusTime);
    return duration.count() >= static_cast<long long>(moveCooldown);
}

// ShapeShifter Constructor
ShapeShifter::ShapeShifter(int posX, int posY, int levelNumber)
    : Enemy(posX, posY, "ShapeShifter", 1, 10, 2000, 900, levelNumber, 120) {} // 0 offset for ShapeShifter


void ShapeShifter::move() {
}

void ShapeShifter::move(int endX, int endY) {
    x = endX;
    y = endY;
}

void ShapeShifter::attack(GameCharacter& target) {
    target.takeDamage(damage);
}

std::unique_ptr<Item> ShapeShifter::die() {
   // std::cout << "Enemy died!" << std::endl;
    return dropItem();
}

std::unique_ptr<Item> ShapeShifter::dropItem() {
    if (rand() % 2 == 0) { // 50% chance to drop an item
        ItemType itemType = static_cast<ItemType>(rand() % 3); // Randomly select an item type
        int minModifier = level * 10; // Minimum modifier based on enemy level
        int maxModifier = (level + 1) * 10; // Maximum modifier based on enemy level
        int itemModifier = minModifier + rand() % (maxModifier - minModifier + 1); // Random modifier within the range
        return std::make_unique<Item>(itemType, static_cast<float>(itemModifier) / 100.0f);
    }
    return nullptr; // No item dropped
}

// Skeleton Constructor
Skeleton::Skeleton(int posX, int posY,int levelNumber)
    : Enemy(posX, posY, "Skeleton", 0, 5, 1500, 600, levelNumber, 85) {} // 1 offset for Skeleton

void Skeleton::move() {
}

void Skeleton::move(int endX, int endY) {
    x = endX;
    y = endY;
}

std::unique_ptr<Item> Skeleton::die() {
    //std::cout << "Enemy died!" << std::endl;
    return dropItem();
}

void Skeleton::attack(GameCharacter& target) {
    target.takeDamage(damage);
}

std::unique_ptr<Item> Skeleton::dropItem() {
    if (rand() % 2 == 0) { // 50% chance to drop an item
        ItemType itemType = static_cast<ItemType>(rand() % 3); // Randomly select an item type
        int minModifier = level * 12; // Minimum modifier based on enemy level
        int maxModifier = (level + 1) * 12; // Maximum modifier based on enemy level
        int itemModifier = minModifier + rand() % (maxModifier - minModifier + 1); // Random modifier within the range
        return std::make_unique<Item>(itemType, static_cast<float>(itemModifier) / 100.0f);
    }
    return nullptr; // No item dropped
}
