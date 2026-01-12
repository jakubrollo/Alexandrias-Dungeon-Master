#ifndef ENEMY_H
#define ENEMY_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <chrono>
#include <memory>
#include "Item.h"

class GameCharacter; // Forward declaration

/**
 * @class Enemy
 * @brief Represents an enemy character in the game.
 */
class Enemy {
public:
    int x; /**< X-coordinate of the enemy */
    int y; /**< Y-coordinate of the enemy */

    int hp = 100; /**< Current hit points of the enemy */
    int maxHp = 100; /**< Maximum hit points of the enemy */

    std::string type; /**< Type of the enemy */
    int level = 1; /**< Level of the enemy */

    int textureOffset; /**< Offset for texture coordinates */

    int damage; /**< Damage dealt by the enemy */

    std::chrono::steady_clock::time_point enterAttackRadiusTime; /**< Time when enemy entered attack radius */
    std::chrono::steady_clock::time_point enterMoveRadiusTime; /**< Time when enemy entered move radius */
    size_t attackCooldown; /**< Cooldown duration for enemy attacks */
    size_t moveCooldown; /**< Cooldown duration for enemy movements */

    /**
     * @brief Constructor for Enemy class.
     * @param posX Initial X-coordinate of the enemy
     * @param posY Initial Y-coordinate of the enemy
     * @param enemyType Type of the enemy
     * @param textureOffset Offset for texture coordinates
     * @param damage Damage dealt by the enemy
     * @param attackCD Cooldown duration for enemy attacks
     * @param moveCD Cooldown duration for enemy movements
     * @param level Level of the enemy
     * @param givenHp Initial hit points of the enemy
     */
    Enemy(int posX, int posY, const std::string& enemyType, int textureOffset, int damage, size_t attackCD, size_t moveCD, int level, int givenHp);

    /**
     * @brief Attack function (pure virtual, to be overridden by derived classes).
     * @param target Reference to the target character to attack
     */
    virtual void attack(GameCharacter& target) = 0;

    /**
     * @brief Move function (pure virtual, to be overridden by derived classes).
     */
    virtual void move() = 0;

    /**
     * @brief Move function with specified destination (pure virtual, to be overridden by derived classes).
     * @param endX X-coordinate of the destination
     * @param endY Y-coordinate of the destination
     */
    virtual void move(int endX, int endY) = 0;

    /**
     * @brief Function to handle enemy's death and drop item (pure virtual, to be overridden by derived classes).
     * @return Unique pointer to the dropped item
     */
    virtual std::unique_ptr<Item> die() = 0;

    /**
     * @brief Function to drop an item when enemy is killed (pure virtual, to be overridden by derived classes).
     * @return Unique pointer to the dropped item
     */
    virtual std::unique_ptr<Item> dropItem() = 0;

    /**
     * @brief Reset the time when enemy entered attack radius.
     */
    void resetAttackRadiusTime();

    /**
     * @brief Reset the time when enemy entered move radius.
     */
    void resetMoveRadiusTime();

    /**
     * @brief Check if it's time for the enemy to attack.
     * @return True if it's time to attack, false otherwise
     */
    bool isTimeToAttack() const;

    /**
     * @brief Check if it's time for the enemy to move.
     * @return True if it's time to move, false otherwise
     */
    bool isTimeToMove() const;
};

/**
 * @class ShapeShifter
 * @brief Represents a shapeshifter enemy.
 */
class ShapeShifter : public Enemy {
public:
    /**
     * @brief Constructor for ShapeShifter class.
     * @param posX Initial X-coordinate of the enemy
     * @param posY Initial Y-coordinate of the enemy
     * @param levelNumber Level number of the enemy
     */
    ShapeShifter(int posX, int posY, int levelNumber);

    void move() override;
    void move(int endX, int endY) override;
    void attack(GameCharacter& target) override;
    std::unique_ptr<Item> die() override;
    std::unique_ptr<Item> dropItem() override;
};

/**
 * @class Skeleton
 * @brief Represents a skeleton enemy.
 */
class Skeleton : public Enemy {
public:
    /**
     * @brief Constructor for Skeleton class.
     * @param posX Initial X-coordinate of the enemy
     * @param posY Initial Y-coordinate of the enemy
     * @param levelNumber Level number of the enemy
     */
    Skeleton(int posX, int posY, int levelNumber);

    void move() override;
    void move(int endX, int endY) override;
    void attack(GameCharacter& target) override;
    std::unique_ptr<Item> die() override;
    std::unique_ptr<Item> dropItem() override;
};

#endif // ENEMY_H
