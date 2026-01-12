# Alexandria's Dungeon Master

## Overview

Welcome to Alexandria’s Dungeon Master, a rogue-like dungeon crawler built using C++ and powered by SFML graphics! Embark on an epic adventure as you explore intricate dungeons, collect valuable loot, and face evil enemies.

## Prerequisites

- CMake 3.8 or higher
- If you are on Windows:
  - [vcpkg](https://github.com/microsoft/vcpkg) for managing dependencies
- If you are on Linux:
  - SFML library (sudo dnf install SFML)

## Build Instructions

1. Clone the repository:

    ```
    git clone https://github.com/yourusername/AlexandriasDungeonMaster.git
    cd AlexandriasDungeonMaster
    ```

(If you want to, you can skip step 2. and 3. open the project in Visual Studio and build the project using Visual Studio.)

2. Create a build directory:

    ```
    mkdir build
    ```

    - On windows use vcpkg to install dependencies based on vcpkg.json:

    ```
    vcpkg install
    ```

3. Run CMake to generate build files:


    - Release version:

    ```
    cd build
    cmake ..
    cmake --build . --config Release
    ```

    OR
    
    - Debug version:

    ```
    cd build
    cmake -DCMAKE_BUILD_TYPE=Debug ..
    cmake --build . --config Debug
    ```

4. Open folder Release (or Debug) where you will find "AlexandriasDungeonMaster.exe".

## Dependencies
The project utilizes the SFML library:

- If you are on Windows, it will be downloaded and configured using vcpkg during the build process.

- If you are on Linux, you need to ensure it is installed on your system (sudo dnf install SFML).

## Running the Game

After successfully building the project, you will find the executable in the build directory. Run the game:

- On Windows:

    ```
    ./AlexandriasDungeonMaster.exe
    ```

- On Linux:

    ```
    ./AlexandriasDungeonMaster
    ```

### Controls

- **Movement:** Use **W**, **A**, **S**, **D** keys to move.
- **Interact -> Pick up Items /  Exit:** Press **E**.
- **Attack:** Aim with your mouse and click to attack enemies.
- **Pause Menu:** Press **ESC** to open the pause menu.
- **Fullscreen:** Press **F** to toggle fullscreen mode.

## Notes

- For Windows, the necessary DLLs will be copied to the output directory after the build.

- The save files are stored inside "saves" folder which is located in the same folder as the AlexandriasDungeonMaster.exe file.

Enjoy your adventure in Alexandria's Dungeon Master!
