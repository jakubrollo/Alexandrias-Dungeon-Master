#include "Menu.h"
#include "GameCore.h"
#include <fstream>

Menu::Menu(int windowLength, int windowHeight) : window(sf::VideoMode(windowLength, windowHeight), "Game Menu"), selectedOption(0) {
    if (!font.loadFromFile("8bitOperatorPlus-Bold.ttf")) {
        std::cerr << "Failed to load font!" << std::endl;
        exit(EXIT_FAILURE);
    }

    titleText.setFont(font);
    titleText.setString("Alexandria's Dungeon Master");
    titleText.setCharacterSize(40);
    titleText.setFillColor(sf::Color::Green);

    newGameText.setFont(font);
    newGameText.setString("New Game");
    newGameText.setCharacterSize(30);
    newGameText.setFillColor(sf::Color::White);

    loadText.setFont(font);
    loadText.setString("Load Game");
    loadText.setCharacterSize(30);
    loadText.setFillColor(sf::Color::White);

    exitText.setFont(font);
    exitText.setString("Exit");
    exitText.setCharacterSize(30);
    exitText.setFillColor(sf::Color::White);

    resize(windowLength, windowHeight);
}

void Menu::run() {
    while (window.isOpen()) {
        handleInput();
        update();
        render();
    }
}


void Menu::resize(int windowLength, int windowHeight) {
    sf::FloatRect visibleArea(0, 0, windowLength, windowHeight);
    window.setView(sf::View(visibleArea));

    float centerX = windowLength / 2.f;
    float centerY = windowHeight / 2.f;

    float scaleY = static_cast<float>(windowHeight) / 600.f;

    titleText.setCharacterSize(static_cast<unsigned int>(40 * scaleY));
    newGameText.setCharacterSize(static_cast<unsigned int>(30 * scaleY));
    loadText.setCharacterSize(static_cast<unsigned int>(30 * scaleY));
    exitText.setCharacterSize(static_cast<unsigned int>(30 * scaleY));

    titleText.setPosition(centerX - titleText.getLocalBounds().width / 2, centerY - titleText.getLocalBounds().height / 2 - 150 * scaleY);

    newGameText.setPosition(centerX - newGameText.getLocalBounds().width / 2, centerY - newGameText.getLocalBounds().height / 2);

    loadText.setPosition(centerX - loadText.getLocalBounds().width / 2, centerY - loadText.getLocalBounds().height / 2 + 50 * scaleY);

    exitText.setPosition(centerX - exitText.getLocalBounds().width / 2, centerY - exitText.getLocalBounds().height / 2 + 100 * scaleY);
}

void Menu::handleInput() {
    sf::Event event;
    int roomSize = 15;
    Game game(1);
    DungeonGenerator generator(roomSize);
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();
        else if (event.type == sf::Event::Resized) {
            resize(event.size.width, event.size.height);
        }
        else if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::F) {
                fullscreen = !fullscreen;
                if (fullscreen) {
                    window.create(sf::VideoMode::getFullscreenModes()[0], "Alexandria's Dungeon Master", sf::Style::Fullscreen);
                }
                else {
                    window.create(sf::VideoMode(800, 600), "Alexandria's Dungeon Master", sf::Style::Default);
                }
                resize(window.getSize().x, window.getSize().y);
            }
            if (!inLoadMenu) {
                if (event.key.code == sf::Keyboard::W || event.key.code == sf::Keyboard::Up)
                    selectedOption = (selectedOption - 1 + 3) % 3;
                else if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S)
                    selectedOption = (selectedOption + 1) % 3;
                else if (event.key.code == sf::Keyboard::Return) {
                    switch (selectedOption) {
                    case 0:

                        generator.generate("level.txt", "player.txt", "enemies.txt");

                        game.setLevelNumber(1);
                        game.initializePlayerInfo("player.txt");
                        game.run(window);

                        resize(window.getSize().x, window.getSize().y);
                        break;
                    case 1:
                        loadGameMenu();
                        inLoadMenu = true;
                        break;
                    case 2:
                        window.close();
                        break;
                    }
                }
            }
            else {
                handleLoadInput(event, game);
            }
        }
    }
}

void Menu::update() {
    if (!inLoadMenu) {
        switch (selectedOption) {
        case 0:
            newGameText.setFillColor(sf::Color::Red);
            loadText.setFillColor(sf::Color::White);
            exitText.setFillColor(sf::Color::White);
            break;
        case 1:
            newGameText.setFillColor(sf::Color::White);
            loadText.setFillColor(sf::Color::Red);
            exitText.setFillColor(sf::Color::White);
            break;
        case 2:
            newGameText.setFillColor(sf::Color::White);
            loadText.setFillColor(sf::Color::White);
            exitText.setFillColor(sf::Color::Red);
            break;
        }
    }
}

void Menu::render() {
    window.clear(sf::Color::Black);
    if (!inLoadMenu) {
        window.draw(titleText);
        window.draw(newGameText);
        window.draw(loadText);
        window.draw(exitText);
    }
    else {
        renderLoadMenu();
    }
    window.display();
}

void Menu::loadGameMenu() {
    saveFolders.clear();
    std::filesystem::create_directory("saves");
    for (const auto& entry : std::filesystem::directory_iterator("saves")) {
        if (entry.is_directory()) {
            saveFolders.push_back(entry.path().filename().string());
        }
    }
    selectedSaveOption = 0;
    loadMenuOffset = 0;
}

void Menu::handleLoadInput(sf::Event& event, Game& game) {
    if (event.key.code == sf::Keyboard::Escape) {
        inLoadMenu = false;
        selectedOption = 1;
    }
    else if (event.key.code == sf::Keyboard::Up) {
        if (selectedSaveOption > 0) {
            selectedSaveOption--;
            if (selectedSaveOption < loadMenuOffset) {
                loadMenuOffset--;
            }
        }
    }
    else if (event.key.code == sf::Keyboard::Down) {
        if (selectedSaveOption < static_cast<int>(saveFolders.size()) - 1) {
            selectedSaveOption++;
            if (selectedSaveOption >= loadMenuOffset + maxVisibleOptions) {
                loadMenuOffset++;
            }
        }
    }
    else if (event.key.code == sf::Keyboard::Return) {
        std::cout << "Loading save: " << saveFolders[selectedSaveOption] << std::endl;

        std::string savePath = "saves/" + saveFolders[selectedSaveOption];
        int levelNumber = 1;

        try {

            std::ifstream extraDataFile(savePath + "/extraData.txt");
            if (extraDataFile.is_open()) {
                extraDataFile >> levelNumber;
                extraDataFile.close();
            }
            else {
                std::cerr << "Failed to open extraData.txt" << std::endl;
            }

            for (const auto& entry : std::filesystem::directory_iterator(savePath)) {
                if (entry.path().filename() != "extraData.txt") {
                    std::filesystem::copy(entry.path(), entry.path().filename(), std::filesystem::copy_options::overwrite_existing);
                }
            }
            std::cout << "Save loaded successfully." << std::endl;
        }
        catch (const std::filesystem::filesystem_error& e) {
            std::cerr << "Error loading save: " << e.what() << std::endl;
        }

        game.setLevelNumber(levelNumber);
        game.initializePlayerInfo("player.txt");
        game.run(window);

        resize(window.getSize().x, window.getSize().y);

        inLoadMenu = false;
        selectedOption = 1;
    }
}

void Menu::renderLoadMenu() {
    window.clear(sf::Color::Black);

    int windowLength = window.getSize().x;
    int windowHeight = window.getSize().y;

    float centerX = windowLength / 2.f;
    float startY = windowHeight / 4.f;

    float scaleX = static_cast<float>(windowLength) / 800.f;
    float scaleY = static_cast<float>(windowHeight) / 600.f;

    sf::Text loadTitleText;
    loadTitleText.setFont(font);
    loadTitleText.setString("Load Game");
    loadTitleText.setCharacterSize(40 * scaleY);
    loadTitleText.setFillColor(sf::Color::Green);
    loadTitleText.setPosition(centerX - loadTitleText.getLocalBounds().width / 2, startY - 60 * scaleY);
    window.draw(loadTitleText);

    for (int i = loadMenuOffset; i < loadMenuOffset + maxVisibleOptions && i < static_cast<int>(saveFolders.size()); ++i) {
        sf::Text saveText;
        saveText.setFont(font);
        saveText.setString(saveFolders[i]);
        saveText.setCharacterSize(static_cast<unsigned int>(30 * scaleY));
        if (i == selectedSaveOption) {
            saveText.setFillColor(sf::Color::Red);
        }
        else {
            saveText.setFillColor(sf::Color::White);
        }
        saveText.setPosition(centerX - saveText.getLocalBounds().width / 2, startY + (i - loadMenuOffset) * 40 * scaleY);
        window.draw(saveText);
    }
}