#ifndef ITEM_H
#define ITEM_H

/**
 * @enum ItemType
 * @brief Enumerates the types of items.
 */
enum class ItemType {
    LANTERN, /**< Lantern item type */
    ARMOR,   /**< Armor item type */
    SWORD    /**< Sword item type */
};

/**
 * @class Item
 * @brief Represents an item in the game.
 */
class Item {
    friend class Dungeon; /**< Friend class for Dungeon access */
private:
    int x = -1; /**< X-coordinate of the item */
    int y = -1; /**< Y-coordinate of the item */
public:
    ItemType type; /**< Type of the item */
  //  int level; /**< Level of the item */
    float modifier; /**< Modifier value of the item */

    /**
     * @brief Constructor for Item class.
     * @param itemType Type of the item
     * @param itemModifier Modifier value of the item
     */
    Item(ItemType itemType, float itemModifier)
        : type(itemType), modifier(itemModifier) {}
};

#endif // ITEM_H