#include <SFML/Graphics.hpp>
#include <iostream>
#include <windows.h>
#include "GameState.hpp"
#include "GraphicBoard.hpp"

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int level = 1;

    GameState game(level);

    int windowWidth, windowHeight;
    float cardSize;
    float gap;

    switch (level) {
    case 1:
        windowWidth = 1000;
        windowHeight = 800;
        cardSize = 150;
        gap = 15;
        break;
    case 2:
        windowWidth = 1200;
        windowHeight = 900;
        cardSize = 120;
        gap = 12;
        break;
    case 3:
        windowWidth = 1400;
        windowHeight = 1000;
        cardSize = 100;
        gap = 10;
        break;
    default:
        windowWidth = 1000;
        windowHeight = 800;
        cardSize = 150;
        gap = 15;
        break;
    }

    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "MEMO Game");

    sf::Font font;
    // Используем шрифт, который точно поддерживает русский язык
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        // Если не получилось, пробуем из папки assets
        if (!font.loadFromFile("assets/arial.ttf")) {
            cerr << "Не удалось загрузить шрифт" << endl;
        }
    }

    GraphicBoard graphic(game, level, font, cardSize, cardSize, gap);

    sf::Clock clock;

    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    if (game.isMemoryMode()) continue;

                    if (graphic.isBackButtonClicked(event.mouseButton.x, event.mouseButton.y)) {
                        cout << "Выход в меню" << endl;
                        window.close();
                        return 0;
                    }

                    int row, col;
                    if (graphic.getCardIndex(event.mouseButton.x, event.mouseButton.y, row, col, window)) {
                        game.onCardClick(row, col);
                        graphic.startFlipAnimation(row, col);
                    }
                }
            }

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                window.close();
            }
        }

        game.onTimeClick(deltaTime);
        graphic.updateAnimations(deltaTime);

        window.clear();
        graphic.draw(window);
        window.display();

        if (game.isWin() || game.isGameOver()) {
            sf::sleep(sf::seconds(2));
            window.close();
        }
    }

    return 0;
}
