### README file [here](../README.md).

## General description:
Rogue-like top-down dungeon crawler displayed in the console.

## Game Mechanics:
### Level Generation:
Each level contains different types of rooms, corridors (and possibly obstacles).

### Inventory System:
The player has several boxes for storing items. Items, especially weapons and armor, have different properties (e.g., increase ATK or DEF). It will be possible to replace e.g. a weapon with a new one, but it will probably not be possible to store multiple items of the same type.

### Combat system:
The player performs an attack by pressing a designated button while standing next to an enemy. 

Enemies will also have the ability to automatically attack the player.

- **Health (HP):** Indicates how much damage the player and enemy can take before dying.
- **Attack (ATK):** Determines the strength of the player's attack.
- **Defense (DEF):** Reduces the damage the player takes.

 After each attack, the damage is calculated based on the characters attack strength and defense. The damage is subtracted from the character's HP. 

After killing an enemy, a random item may "drop" out of the enemy for the player to pick up.
 
 **Death:** If the player's HP drops to zero or lower, the player will die and a replay option menu will appear.

## User Interface:

**Main Menu:**

- New Game, Load Game, Quit.

**Pause:**

- A smaller menu that can be called while playing.
- Save Game, Return to Menu.

**Save/Load:**

- Save and load game state to files (level + player state).


**Game screen:**
- Most of it will be obscured by an overhead view of the map and the playable character.
- Character stats will be visible below the map and the inventory will probably be visible too, or the inventory will open after pressing a key.


## Controls:
The player will control the character using the keyboard. Here are the basic controls:

- **Movement:**
  - The up, down, left, right arrow keys allow the player to move around the level.

- **Attack:**
  - By pressing the designated button, the player will perform an attack on the enemy if he is standing next to him.

- **Interaction:**
  - A key for interaction, such as collecting items or other actions in the game world.

- **Pause:**
  - Press the pause key to display a smaller menu with the option to save the game and return to the main menu. (Orientation in the menu is probably also by using the arrow keys)