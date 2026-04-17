#ifndef GRAPHIC_BOARD_HPP
#define GRAPHIC_BOARD_HPP

#include <SFML/Graphics.hpp>
#include "GameState.hpp"

using namespace std;

class GraphicBoard {
private:
    GameState& gameState;
    int level;
    int rows, cols;
    float cardWidth, cardHeight;
    float gap;
    float topMargin;

    sf::Texture backTexture;
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
    sf::Sprite cardSprite;
    sf::Font font;
    sf::Text cardText;
    sf::Text statsText;
    sf::Text backButtonText;

    static const int MAX_PAIRS = 32;
    sf::Texture frontTextures[MAX_PAIRS + 1];

    bool flipAnimating;
    int flipRow, flipCol;
    float flipProgress;
    sf::Clock flipClock;

    bool mistakeAnimating;
    int mistakeRow1, mistakeCol1, mistakeRow2, mistakeCol2;
    float mistakeTimer;

    bool isBackButtonHovered;
    sf::RectangleShape backButton;

    void loadAssets();
    void loadCardTextures();
    void drawCard(sf::RenderWindow& window, int row, int col, float x, float y);
    void drawStats(sf::RenderWindow& window);
    void drawBackButton(sf::RenderWindow& window);

public:
    GraphicBoard(GameState& gs, int lvl, sf::Font& f, float w, float h, float g);

    void draw(sf::RenderWindow& window);
    void updateAnimations(float deltaTime);
    void startFlipAnimation(int row, int col);
    void startMistakeAnimation(int row1, int col1, int row2, int col2);

    bool getCardIndex(int mouseX, int mouseY, int& row, int& col, const sf::RenderWindow& window) const;
    bool isBackButtonClicked(int mouseX, int mouseY) const;
};

#endif
