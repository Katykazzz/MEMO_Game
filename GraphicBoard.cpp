#include "GraphicBoard.hpp"
#include <cmath>
#include <iostream>
#include <windows.h>

using namespace std;

GraphicBoard::GraphicBoard(GameState& gs, int lvl, sf::Font& f, float w, float h, float g)
    : gameState(gs), level(lvl), rows(gs.getRows()), cols(gs.getCols()),
    cardWidth(w), cardHeight(h), gap(g), topMargin(80.0f),
    font(f), flipAnimating(false), mistakeAnimating(false), isBackButtonHovered(false) {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    loadAssets();
    loadCardTextures();

    cardText.setFont(font);
    cardText.setCharacterSize(static_cast<int>(cardWidth / 3));
    cardText.setFillColor(sf::Color::Black);

    statsText.setFont(font);
    statsText.setCharacterSize(24);
    statsText.setFillColor(sf::Color::White);

    backButton.setSize(sf::Vector2f(120, 45));
    backButton.setFillColor(sf::Color(100, 100, 100));
    backButton.setOutlineThickness(2);
    backButton.setOutlineColor(sf::Color(200, 200, 200));
    backButton.setPosition(15, 20);

    backButtonText.setFont(font);
    backButtonText.setString(L"В МЕНЮ");
    backButtonText.setCharacterSize(22);
    backButtonText.setFillColor(sf::Color::White);
    backButtonText.setPosition(25, 28);
}

void GraphicBoard::loadAssets() {
    string backPath = "assets/level" + to_string(level) + "_back.png";
    string bgPath = "assets/level" + to_string(level) + "_bg.png";

    if (!backTexture.loadFromFile(backPath)) {
        cerr << "Не удалось загрузить: " << backPath << endl;
        backTexture.create(static_cast<int>(cardWidth), static_cast<int>(cardHeight));
        sf::Image img;
        sf::Color color;
        switch (level) {
        case 1: color = sf::Color(70, 70, 200); break;
        case 2: color = sf::Color(200, 70, 70); break;
        case 3: color = sf::Color(70, 200, 70); break;
        default: color = sf::Color(100, 100, 100);
        }
        img.create(static_cast<int>(cardWidth), static_cast<int>(cardHeight), color);
        backTexture.update(img);
    }

    if (!backgroundTexture.loadFromFile(bgPath)) {
        cerr << "Не удалось загрузить: " << bgPath << endl;
        backgroundTexture.create(1, 1);
        sf::Image img;
        sf::Color bgColor;
        switch (level) {
        case 1: bgColor = sf::Color(50, 100, 50); break;
        case 2: bgColor = sf::Color(200, 150, 50); break;
        case 3: bgColor = sf::Color(100, 80, 50); break;
        default: bgColor = sf::Color(50, 50, 50);
        }
        img.create(1, 1, bgColor);
        backgroundTexture.update(img);
    }

    backgroundSprite.setTexture(backgroundTexture);
}

void GraphicBoard::loadCardTextures() {
    int totalPairs = gameState.getTotalPairs();

    for (int i = 1; i <= totalPairs && i <= MAX_PAIRS; i++) {
        string path = "assets/level" + to_string(level) + "_card_" + to_string(i) + ".png";
        if (!frontTextures[i].loadFromFile(path)) {
            cerr << "Не удалось загрузить: " << path << endl;
            frontTextures[i].create(static_cast<int>(cardWidth), static_cast<int>(cardHeight));
            sf::Image img;
            img.create(static_cast<int>(cardWidth), static_cast<int>(cardHeight), sf::Color(200, 200, 200));
            frontTextures[i].update(img);
        }
    }
}

void GraphicBoard::drawCard(sf::RenderWindow& window, int row, int col, float x, float y) {
    CardState state = gameState.getCardState(row, col);
    bool isMemory = gameState.isMemoryMode();

    if (state == CardState::matched) return;

    if (isMemory || state == CardState::revealed) {
        int value = gameState.getCardValue(row, col);
        if (value >= 1 && value <= MAX_PAIRS) {
            sf::Sprite frontSprite;
            frontSprite.setTexture(frontTextures[value]);
            frontSprite.setScale(cardWidth / frontTextures[value].getSize().x,
                cardHeight / frontTextures[value].getSize().y);
            frontSprite.setPosition(x, y);

            if (mistakeAnimating &&
                ((row == mistakeRow1 && col == mistakeCol1) ||
                    (row == mistakeRow2 && col == mistakeCol2))) {
                frontSprite.setColor(sf::Color(255, 100, 100));
            }
            window.draw(frontSprite);
        }
        else {
            cardSprite.setTexture(backTexture);
            cardSprite.setScale(cardWidth / backTexture.getSize().x,
                cardHeight / backTexture.getSize().y);
            cardSprite.setPosition(x, y);
            window.draw(cardSprite);

            cardText.setString(to_string(value));
            sf::FloatRect textRect = cardText.getLocalBounds();
            cardText.setPosition(x + cardWidth / 2 - textRect.width / 2,
                y + cardHeight / 2 - textRect.height / 2);
            window.draw(cardText);
        }
    }
    else {
        cardSprite.setTexture(backTexture);
        cardSprite.setScale(cardWidth / backTexture.getSize().x,
            cardHeight / backTexture.getSize().y);
        cardSprite.setPosition(x, y);

        if (mistakeAnimating &&
            ((row == mistakeRow1 && col == mistakeCol1) ||
                (row == mistakeRow2 && col == mistakeCol2))) {
            cardSprite.setColor(sf::Color(255, 100, 100));
        }
        else {
            cardSprite.setColor(sf::Color::White);
        }
        window.draw(cardSprite);
    }
}

void GraphicBoard::drawStats(sf::RenderWindow& window) {
    wstring stats = L"Пары: " + to_wstring(gameState.getPairsFound()) + L"/" +
        to_wstring(gameState.getTotalPairs()) +
        L"   Ходы: " + to_wstring(gameState.getMoves());

    if (gameState.getLivesLeft() >= 0) {
        stats += L"   Жизни: " + to_wstring(gameState.getLivesLeft());
    }

    if (gameState.getTimeLeft() > 0) {
        stats += L"   Время: " + to_wstring(static_cast<int>(gameState.getTimeLeft()));
    }

    statsText.setString(stats);
    sf::FloatRect statsBounds = statsText.getLocalBounds();
    statsText.setPosition(window.getSize().x - statsBounds.width - 20, 30);
    window.draw(statsText);
}
void GraphicBoard::drawBackButton(sf::RenderWindow& window) {
    if (isBackButtonHovered) {
        backButton.setFillColor(sf::Color(150, 150, 150));
    }
    else {
        backButton.setFillColor(sf::Color(100, 100, 100));
    }

    window.draw(backButton);

    backButtonText.setString(L"В МЕНЮ");
    window.draw(backButtonText);
}

void GraphicBoard::draw(sf::RenderWindow& window) {
    sf::Vector2u windowSize = window.getSize();
    backgroundSprite.setScale(static_cast<float>(windowSize.x) / backgroundTexture.getSize().x,
        static_cast<float>(windowSize.y) / backgroundTexture.getSize().y);
    window.draw(backgroundSprite);

    float totalWidth = cols * cardWidth + (cols - 1) * gap;
    float startX = (windowSize.x - totalWidth) / 2;
    float startY = topMargin;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            float x = startX + j * (cardWidth + gap);
            float y = startY + i * (cardHeight + gap);
            drawCard(window, i, j, x, y);
        }
    }

    drawStats(window);
    drawBackButton(window);
}

void GraphicBoard::updateAnimations(float deltaTime) {
    if (flipAnimating) {
        flipProgress += deltaTime / 0.2f;
        if (flipProgress >= 1.0f) {
            flipAnimating = false;
        }
    }

    if (mistakeAnimating) {
        mistakeTimer -= deltaTime;
        if (mistakeTimer <= 0) {
            mistakeAnimating = false;
        }
    }
}

void GraphicBoard::startFlipAnimation(int row, int col) {
    flipRow = row;
    flipCol = col;
    flipProgress = 0;
    flipAnimating = true;
    flipClock.restart();
}

void GraphicBoard::startMistakeAnimation(int row1, int col1, int row2, int col2) {
    mistakeRow1 = row1;
    mistakeCol1 = col1;
    mistakeRow2 = row2;
    mistakeCol2 = col2;
    mistakeTimer = 0.5f;
    mistakeAnimating = true;
}

bool GraphicBoard::getCardIndex(int mouseX, int mouseY, int& row, int& col, const sf::RenderWindow& window) const {
    sf::Vector2u windowSize = window.getSize();
    float totalWidth = cols * cardWidth + (cols - 1) * gap;
    float startX = (windowSize.x - totalWidth) / 2;
    float startY = topMargin;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            float x = startX + j * (cardWidth + gap);
            float y = startY + i * (cardHeight + gap);

            if (mouseX >= x && mouseX <= x + cardWidth &&
                mouseY >= y && mouseY <= y + cardHeight) {
                row = i;
                col = j;
                return true;
            }
        }
    }
    return false;
}

bool GraphicBoard::isBackButtonClicked(int mouseX, int mouseY) const {
    sf::FloatRect buttonRect = backButton.getGlobalBounds();
    return buttonRect.contains(static_cast<float>(mouseX), static_cast<float>(mouseY));
}
