#include "GameCharacter.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>

class Dungeon;

GameCharacter::GameCharacter(int gameWidth, int gameLength, int charWidth, int charLength, const std::string& itemSet)
    : gameWindowWidth(gameWidth), gameWindowLength(gameLength),
    characterWindowWidth(charWidth), characterWindowLength(charLength) {
    i_tileset.loadFromFile(itemSet);
    profile_simple.loadFromFile("profile_simple.png");
    profile_helmet.loadFromFile("profile_helmet.png");
}

void GameCharacter::equipItem(std::unique_ptr<Item>&& item) {
    switch (item->type) {
    case ItemType::LANTERN:
        lantern = std::move(item);
        setLight();
        break;
    case ItemType::ARMOR:
        armor = std::move(item);
        setArmorPoints();
        break;
    case ItemType::SWORD:
        sword = std::move(item);
        setDamage();
        break;
    default:
        std::cout << "Unknown item type." << std::endl;
        break;
    }
}

void GameCharacter::takeDamage(int damage) {
    if (armorPoints > 0) {
        armorPoints -= damage;
        if (armorPoints < 0) {
            // If damage exceeds armor points, deduct the excess from health points
            hp += armorPoints;
            armorPoints = 0;
            armor = nullptr;
        }
    }
    else {
        hp -= damage;
    }

    if (hp <= 0) {
        std::cout << "Character died!" << std::endl;
        hp = 0;
    }
}


bool GameCharacter::canAttack() {
    return attackClock.getElapsedTime() >= attackCooldown;
}

void GameCharacter::setArmorPoints() {
    armorPoints = (baseArmorPoints + armor->modifier * baseArmorPoints);
}

void GameCharacter::setLight() {
    light = baseLight + lantern->modifier * baseLight;
}

void GameCharacter::setDamage() {
    damage = baseDamage + sword->modifier * baseDamage;
}

void GameCharacter::DisplayInventory(sf::RenderWindow& window) {
    sf::Font font;
    if (!font.loadFromFile("8bitOperatorPlus-Bold.ttf")) {
        std::cerr << "Failed to load font!" << std::endl;
        return;
    }

    // Display character
    double inventorySizeCoefficient = 0.9;
    int borderThickness = 4;

    sf::RectangleShape characterBox(sf::Vector2f(characterWindowWidth,characterWindowLength));
    characterBox.setFillColor(sf::Color::Transparent);
    characterBox.setOutlineColor(sf::Color::White);
    characterBox.setOutlineThickness(borderThickness);
    characterBox.setPosition(borderThickness,borderThickness);
    window.draw(characterBox);

    // Display Damage and Light
    sf::Text damageText("Damage: " + std::to_string(damage), font);
    damageText.setCharacterSize(characterWindowLength / 8);
    damageText.setFillColor(sf::Color::Red); // Set color for damage
    damageText.setPosition(borderThickness * 2 + 10 + characterWindowLength, characterWindowLength / 2);
    window.draw(damageText);

    sf::Text lightText("Light: " + std::to_string(static_cast<int>(light)), font); // Convert to int
    lightText.setCharacterSize(characterWindowLength / 8);
    lightText.setFillColor(sf::Color::Yellow); // Set color for light
    lightText.setPosition(characterWindowWidth - borderThickness * 2 - lightText.getLocalBounds().width - 10, characterWindowLength / 2);
    window.draw(lightText);

    // Display HP and Armor Points
    sf::Text hpText("HP: " + std::to_string(hp), font);
    hpText.setCharacterSize(characterWindowLength / 8);
    hpText.setFillColor(sf::Color::Green); // Set color for HP
    hpText.setPosition(borderThickness * 2 + 10 + characterWindowLength, characterWindowLength / 5);
    window.draw(hpText);

    sf::Text armorText("Armor: " + std::to_string(armorPoints), font);
    armorText.setCharacterSize(characterWindowLength / 8);
    armorText.setFillColor(sf::Color(169, 169, 169)); // Set color for armor
    armorText.setPosition(characterWindowWidth - borderThickness * 2 - lightText.getLocalBounds().width - 10, characterWindowLength / 5);
    window.draw(armorText);


    sf::RectangleShape characterProfile(sf::Vector2f(characterWindowLength, characterWindowLength));
    if (!armor) {
        characterProfile.setTexture(&profile_simple);
    }
    else {
        characterProfile.setTexture(&profile_helmet);
    }
    characterProfile.setOutlineColor(sf::Color::White);
    characterProfile.setOutlineThickness(borderThickness);
    characterProfile.setPosition(borderThickness, borderThickness);
    window.draw(characterProfile);

    // Display inventory boxes (sword, armor, boots)
    sf::RectangleShape inventoryBox(sf::Vector2f(inventorySizeCoefficient * characterWindowLength, inventorySizeCoefficient * characterWindowLength));
    inventoryBox.setFillColor(sf::Color(64, 64, 64));
    inventoryBox.setOutlineColor(sf::Color::White);
    inventoryBox.setOutlineThickness(borderThickness);

    for (int i = 0; i < 3; ++i) {
        inventoryBox.setPosition(borderThickness, i * inventorySizeCoefficient * characterWindowLength + characterWindowLength + 2 * borderThickness);
        window.draw(inventoryBox);

        // Check if the character has an item equipped in this slot
        std::unique_ptr<Item>* equippedItem = nullptr;
        sf::RectangleShape itemRect(sf::Vector2f(tileSizeConst, tileSizeConst));
        switch (i) {
        case 0:
            equippedItem = &armor;
            break;
        case 1:
            equippedItem = &sword;
            break;
        case 2:
            equippedItem = &lantern;
            break;
        }

        // If an item is equipped, draw its texture in the inventory box
        if (*equippedItem != nullptr) {
            int tu = static_cast<int>((*equippedItem)->type) * tileSizeConst; // Calculate texture offset
            int tv = 0; // Assuming items are on the first row of the texture
            itemRect.setTexture(&i_tileset);
            itemRect.setTextureRect(sf::IntRect(tu, tv, tileSizeConst, tileSizeConst));
            itemRect.setSize(sf::Vector2f(inventorySizeCoefficient * characterWindowLength, inventorySizeCoefficient * characterWindowLength));
            itemRect.setPosition(borderThickness, i * inventorySizeCoefficient * characterWindowLength + characterWindowLength + 2 * borderThickness);
            window.draw(itemRect);
        }
    }
}


void GameCharacter::setGameSizes(int newScreenWidth, int newScreenLength, int newCharWidth, int newCharLength) {
    gameWindowWidth = newScreenWidth;
    gameWindowLength = newScreenLength;
    characterWindowWidth = newCharWidth;
    characterWindowLength = newCharLength;
}

void GameCharacter::attack(int targetX, int targetY, Dungeon& dungeon) {
    if (canAttack()) {
        if (dungeon.isWalkable(targetX, targetY)) {
            dungeon.damageEnemy(targetX, targetY, damage);
            attackClock.restart(); // Reset the cooldown timer
        }
    }
}