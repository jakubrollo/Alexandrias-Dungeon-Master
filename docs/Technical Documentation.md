# Alexandria's Dungeon Master

### README file [here](../README.md).

## Table of Contents
1. [Introduction](#introduction)
2. [Files Overview](#files-overview)
3. [Game Initialization](#game-initialization)
4. [Game Saving and Loading](#game-saving-and-loading)
5. [New Game Generation](#new-game-generation)
6. [Main Game Loop](#main-game-loop)
7. [Dungeon Class](#dungeon-class)
    - [Astar Pathfinding](#astar-pathfinding)
    - [Enemy and Item Handling](#enemy-and-item-handling)
    - [Graphics and Shaders](#graphics-and-shaders)
8. [CMake](#cmake)
9. [Font](#font)
10. [Future Improvements](#future-improvements)
    - [Technical Improvements](#technical-improvements)
    - [Gameplay Improvements](#gameplay-improvements)
11. [References](#references)

## Introduction
"Alexandria's Dungeon Master" is a C++ game using SFML that uses procedural generation (using Binary Space Trees) to create dungeon levels, implemented with A* pathfinding for enemy movements and level layout. The game involves navigating through dungeons, fighting enemies, and collecting items.

## Files Overview
- `AlexandriasDungeonMaster.cpp` - Main entry point of the game.

- `Astar.cpp` - Implementation of the A* pathfinding algorithm.
- `Astar.h`

- `Dungeon.cpp` - : Implementation of the dungeon object.
- `Dungeon.h`

- `DungeonGenerator.cpp`- Implementation of the dungeon generation algorithm.
- `DungeonGenerator.h`

- `Enemy.cpp` - Implementation of enemy behavior.
- `Enemy.h`

- `GameCharacter.cpp`- Implementation of main player character behavior.
- `GameCharacter.h`

- `GameCore.cpp` - Core game loop and state management with input handling.
- `GameCore.h`

- `Item.h` - Implementation of items pickable by player.

- `Menu.cpp` - Implementation of the main game menu.
- `Menu.h`

- `Constants.h` - File containing game constants.
- (`CMakeLists.txt`) 

## Game Initialization
The program starts by initializing the `Menu`, which tracks the selected options:
- **Load Game**: Allows selecting from saved files located in the `saves` folder, named using the `Year-month-day_hour-minute-second` format.
- **New Game**: Initiates a new game by generating a new level.

## Game Saving and Loading
When saving, the game creates three files inside the specific `Year-month-day_hour-minute-second` file:
- `level.txt`: Contains the layout of the level, where each tile type is represented by a number.
- `player.txt`: Contains player location, health, and inventory.
- `enemies.txt`: Contains positions and types of enemies.

### Loading Mechanism
- The game reloads levels from the `level.txt`, `player.txt`, and `enemies.txt` files.
- Enemy health and items on the ground are not saved, hence reset upon loading.

## New Game Generation
When starting a new game:
- A level is generated using a binary space tree algorithm (detailed in [this article](https://medium.com/@guribemontero/dungeon-generation-using-binary-space-trees-47d4a668e2d0)).
- Enemies are randomly placed in rooms:
  - 5% chance: No enemies
  - 5% chance: 3 enemies
  - 20% chance: 2 enemies
  - 50% chance: 1 enemy
- Enemy types are also chosen at random:
  - 20% chance: Shapeshifter (harder enemy)
  - 80% chance: Skeleton
- The A* algorithm is used to determine the furthest points for spawn and exit locations.
-You also have the flexibility to define the dungeon's dimensions, including the maximum and minimum width and height of rooms and corridors. Additionally, parameters such as the corridor margin (which remains unused in the current implementation) and the thickness of walls (trimTiles) can be customized to tailor the dungeon layout to your preferences.

The finding of the furthest points in the level is most probably the slowest part in the entire generation because it tries to find the path between all the different combinations of positions using the A* and then picks the longest path. I tried to optimize it a bit so only points between two halves are searched which helped a bit but at the cost that it won't always find the furthest points (because the furthest point can actually be in the same half).
 I think this is also a part which can definetly be improved. I also made it so that the levels get larger as the player progresses so it actually gets slower and slower as you progress. 

## Main Game Loop
Handled in `GameCore`:
- Initializes player and dungeon from saved files (the player from the player.txt file and the dungeon using the level.txt and enemies.txt file).
- Sets UI window sizes based on game window dimensions.
- Enters the main game loop:
  - Checks for input.
  - Updates and draws the player UI and dungeon.
  - Handles state transitions between `Playing` and `Paused`.
- We can leave this loop only if we choose exit in the smaller menu or when we get to the level exit. If we get to the level exit the gamecore is reloaded with the new generated level (using the generator) and the cycle repeats. 

## Dungeon Class

- Representation: It stores the layout of the dungeon as a matrix, along with references to the player character and collections of enemies and items.

- Rendering: Utilizing SFML, it handles rendering of the dungeon environment, including tiles, enemies, items, and player characters. Generates correct textures and vertex arrays for OpenGL.

- Pathfinding: It incorporates an A* pathfinding algorithm for enemy movement within the dungeon.

- Interaction: The class manages interactions between the player character, enemies, and items, handling movement, attacks, and item pickups.

- Loading: It loads dungeon layout, enemy sets, and player character data from external files.

- Update: It provides functionality to update the state of the dungeon environment during gameplay, including enemy movements, attacks and player interactions.

Utility: Additionally, it offers utility functions to check tile walkability, enemy presence, damage calculation, item pickup, and exit detection.

### Astar Pathfinding

- Astar algorithm is used for pathfinding, both for enemy AI and finding spawn and exit locations.
- Manhatton distance is used as the heuristic for Astar.
- the pathfinding for enemies also rely on the position of other enemies so that two enemies think of themselves as obstacles.

### Enemy and Item Handling
- Enemies and items are stored in vectors. (It would be probably better if they were stored in a matrix based on their position so that checking if an enemy or item is at a given position is faster.)
- Enemy movement and attack are proximity-based. (isPlayerWithinRadius function)
- Items have a 50% drop rate from enemies, with equal chances (33%) for each item type.
- Item modifiers increase with level number (this number says how many level has the player visited).

### Graphics and Shaders
- Uses 5 texture tiles:
  - `enemies.png`: Enemy textures.
  - `items.png`: Item textures.
  - `tileset.png`: Tile and player textures.
  - 2 Additional textures for character close-ups in the corner.
- Light effect around the player created using `vertex_shader.vert` and `fragment_shader.frag` shaders.

 (I haven't found many examples on how to use shaders in SFML so I followed a few tutorials from this tutorial series: [SFML Shader Tutorials](https://www.youtube.com/watch?v=3ypdBvKKWLU&t=817s&ab_channel=SurajSharma) )

## CMake
The CMake configuration in CMakeLists.txt sets up the project for building "Alexandria's Dungeon Master". It specifies the project name, minimum required CMake version, and sets the C++ standard to C++20. Additionally, it links the project with the necessary SFML libraries for graphics, window, and system functionalities.

For Windows systems, it copies necessary SFML DLL files based on the build type (Debug or Release) and sets appropriate paths for SFML libraries. (Because I couldn't find a way to do it without the copying). Finally, it copies source files from the "Sources" directory to the output directory after build completion.

## Font

- Font used: [8BitOperatorPlus](https://www.1001freefonts.com/8-bit-operator.font). 

## Future Improvements
### Technical Improvements:
- Implementing user-defined folder names for saved games.
- Optimizing the A* pathfinding process for level generation.
- Using a matrix to store enemies and items for faster position checks.

### Gameplay improvementes:
- Dropping of items.
- Boss enemy type
- Chests
- maybe Room templates
- smaller UI map

## References
- [Dungeon Generation using Binary Space Trees](https://medium.com/@guribemontero/dungeon-generation-using-binary-space-trees-47d4a668e2d0)
- [SFML Shader Tutorials](https://www.youtube.com/watch?v=3ypdBvKKWLU&t=817s&ab_channel=SurajSharma)
- [8BitOperatorPlus Font](https://www.1001freefonts.com/8-bit-operator.font)
