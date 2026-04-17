#ifndef GAME_STATE_HPP
#define GAME_STATE_HPP

#include "Board.hpp"
#include "LevelConfig.hpp"

class GameState {
private:
    Board board;
    LevelConfig config;

    int livesLeft;
    int hintsLeft;
    float timeLeft;
    int moves;
    int pairsFound;

    bool waitingForSecond;
    int firstRow, firstCol;
    int secondRow, secondCol;

    bool gameOver;
    bool win;

    // Для автоматического закрытия карточек
    float closeCardsTimer;
    bool needToCloseCards;

    // Для режима запоминания в начале игры
    float memoryTimer;
    bool memoryMode;

    // Для задержки при совпадении
    float matchDelayTimer;
    bool needToRemovePair;
    int matchRow1, matchCol1, matchRow2, matchCol2;

    void checkWin();
    void checkGameOver();
    void showAllCards();
    void hideAllCards();

public:
    GameState(int level);

    void onCardClick(int row, int col);
    void onTimeClick(float deltaTime);
    bool useHint(int& row1, int& col1, int& row2, int& col2);
    void reset();

    int getRows() const;
    int getCols() const;
    CardState getCardState(int row, int col) const;
    int getCardValue(int row, int col) const;

    int getLivesLeft() const;
    int getHintsLeft() const;
    float getTimeLeft() const;
    int getMoves() const;
    int getPairsFound() const;
    int getTotalPairs() const;

    bool isGameOver() const;
    bool isWin() const;
    bool isWaitingForSecond() const;
    bool isMemoryMode() const;
};

#endif