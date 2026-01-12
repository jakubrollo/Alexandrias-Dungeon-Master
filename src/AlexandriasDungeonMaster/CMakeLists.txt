cmake_minimum_required (VERSION 3.12)

# Pokud je to podporováno, povolte Opětovné načítání za provozu pro kompilátory MSVC.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

# Set project name
project(AlexandriasDungeonMaster LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)

set(CMAKE_PREFIX_PATH "${PROJECT_SOURCE_DIR}/vcpkg_installed/x64-windows/share/sfml")

set(CMAKE_INSTALL_BINDIR ${CMAKE_INSTALL_PREFIX})


# Add executable
add_executable(AlexandriasDungeonMaster
    "AlexandriasDungeonMaster.cpp"
    "Dungeon.cpp"
    "Dungeon.h"
    "GameCore.cpp"
    "GameCore.h"
    "GameCharacter.cpp"
    "GameCharacter.h"
    "Menu.cpp"
    "Menu.h"
    "Constants.h"
    "Enemy.h"
    "Astar.h"
    "Astar.cpp"
    "Item.h"
    "Enemy.cpp"
    "DungeonGenerator.cpp"
    "DungeonGenerator.h")

target_link_libraries(AlexandriasDungeonMaster PRIVATE sfml-graphics sfml-window sfml-system)

if(WIN32)
    find_package(SFML COMPONENTS graphics window system REQUIRED)
    set(SFML_ROOT "${PROJECT_SOURCE_DIR}/vcpkg_installed/x64-windows")
    # Only copy SFML DLL files in Debug mode
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        file(GLOB SFML_DLLS "${SFML_ROOT}/debug/bin/*.dll")
        foreach(DLL ${SFML_DLLS})
            add_custom_command(TARGET AlexandriasDungeonMaster POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${DLL}"
                    $<TARGET_FILE_DIR:AlexandriasDungeonMaster>
                COMMENT "Copying ${DLL} to $<TARGET_FILE_DIR:AlexandriasDungeonMaster>"
            )
        endforeach()

        add_custom_command(TARGET AlexandriasDungeonMaster POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/vcpkg_installed/vcpkg/pkgs/sfml_x64-windows/debug/bin/"
            $<TARGET_FILE_DIR:AlexandriasDungeonMaster>
        COMMAND_EXPAND_LISTS
        )

    else()
        file(GLOB SFML_DLLS "${SFML_ROOT}/bin/*.dll")
        foreach(DLL ${SFML_DLLS})
            add_custom_command(TARGET AlexandriasDungeonMaster POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${DLL}"
                    $<TARGET_FILE_DIR:AlexandriasDungeonMaster>
                COMMENT "Copying ${DLL} to $<TARGET_FILE_DIR:AlexandriasDungeonMaster>"
            )
        endforeach()

        add_custom_command(TARGET AlexandriasDungeonMaster POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/vcpkg_installed/vcpkg/pkgs/sfml_x64-windows/bin/"
            $<TARGET_FILE_DIR:AlexandriasDungeonMaster>
        COMMAND_EXPAND_LISTS
        )
    endif()
endif()

add_custom_command(TARGET AlexandriasDungeonMaster POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/Sources/"
            $<TARGET_FILE_DIR:AlexandriasDungeonMaster>)