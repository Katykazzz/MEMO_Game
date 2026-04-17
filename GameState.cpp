#include "GameState.hpp"
#include <iostream>
#include <windows.h>
using namespace std;

GameState::GameState(int level) :
    config(getLevelConfig(level)),
    board(config.rows, config.cols),
    waitingForSecond(false),
    firstRow(-1), firstCol(-1),
    secondRow(-1), secondCol(-1),
    gameOver(false), win(false),
    closeCardsTimer(0.0f),
    needToCloseCards(false),
    memoryTimer(config.memoryTime),
    memoryMode(true),
    matchDelayTimer(0.0f),
    needToRemovePair(false),
    matchRow1(-1), matchCol1(-1), matchRow2(-1), matchCol2(-1) {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    reset();
    showAllCards();
    cout << "GameState создан для уровня " << level << " время запоминания: " << config.memoryTime << " сек" << endl;
}

}
void GameState::reset() {
    board = Board(config.rows, config.cols);
    board.generatePairs();

    livesLeft = config.maxLives;
    hintsLeft = config.maxHints;
    timeLeft = config.turnTime;
    moves = 0;
    pairsFound = 0;

    waitingForSecond = false;
    firstRow = firstCol = -1;
    secondRow = secondCol = -1;
    win = false;
    gameOver = false;
    closeCardsTimer = 0.0f;
    needToCloseCards = false;

    memoryTimer = config.memoryTime;
    memoryMode = true;
    showAllCards();

    matchDelayTimer = 0.0f;
    needToRemovePair = false;
    matchRow1 = matchCol1 = matchRow2 = matchCol2 = -1;

    cout << "Игра сброшена" << endl;
}

void GameState::showAllCards() {
    for (int i = 0; i < config.rows; i++) {
        for (int j = 0; j < config.cols; j++) {
            board.revealCard(i, j);
        }
    }
}

void GameState::hideAllCards() {
    for (int i = 0; i < config.rows; i++) {
        for (int j = 0; j < config.cols; j++) {
            if (board.getCardState(i, j) != CardState::matched) {
                board.hideCard(i, j);
            }
        }
    }
}

void GameState::onCardClick(int row, int col) {
    if (gameOver || win) return;
    if (needToCloseCards) return;
    if (memoryMode) return;
    if (needToRemovePair) return;

    CardState state = board.getCardState(row, col);
    if (state != CardState::hidden) return;

    if (!waitingForSecond) {
        board.revealCard(row, col);
        firstRow = row;
        firstCol = col;
        waitingForSecond = true;
    }
    else {
        board.revealCard(row, col);
        secondRow = row;
        secondCol = col;
        moves++;

        if (board.checkMatch(firstRow, firstCol, secondRow, secondCol)) {
            // СОВПАДЕНИЕ - показываем 0.8 секунды, потом удаляем
            matchRow1 = firstRow;
            matchCol1 = firstCol;
            matchRow2 = secondRow;
            matchCol2 = secondCol;
            needToRemovePair = true;
            matchDelayTimer = 0.8f;  // 0.8 секунды
            waitingForSecond = false;
        }
        else {
            // НЕ СОВПАДЕНИЕ
            if (config.maxLives > 0) {
                livesLeft--;
                timeLeft += config.penaltyTime;
            }
            needToCloseCards = true;
            closeCardsTimer = 0.9f;
            waitingForSecond = false;
        }
        checkGameOver();
    }
}

void GameState::onTimeClick(float deltaTime) {
    if (gameOver || win) return;

    // Режим запоминания
    if (memoryMode) {
        memoryTimer -= deltaTime;
        if (memoryTimer <= 0) {
            memoryMode = false;
            hideAllCards();
            cout << "Режим запоминания закончен, карточки скрыты" << endl;
        }
        return;
    }

    // Задержка при совпадении (показываем пару 0.8 секунды)
    if (needToRemovePair) {
        matchDelayTimer -= deltaTime;
        if (matchDelayTimer <= 0) {
            board.removePair(matchRow1, matchCol1, matchRow2, matchCol2);
            pairsFound++;
            timeLeft = config.turnTime;
            needToRemovePair = false;
            matchRow1 = matchCol1 = matchRow2 = matchCol2 = -1;
            checkWin();
        }
        return;
    }

    // Закрытие несовпавших карточек
    if (needToCloseCards) {
        closeCardsTimer -= deltaTime;
        if (closeCardsTimer <= 0) {
            board.hideCard(firstRow, firstCol);
            board.hideCard(secondRow, secondCol);
            needToCloseCards = false;
            firstRow = firstCol = -1;
            secondRow = secondCol = -1;
        }
        return;
    }

    // Таймер хода
    if (config.turnTime > 0 && waitingForSecond && !gameOver && !needToCloseCards) {
        timeLeft -= deltaTime;
        if (timeLeft <= 0) {
            board.hideCard(firstRow, firstCol);
            waitingForSecond = false;
            timeLeft = config.turnTime;
            if (config.maxLives > 0) livesLeft--;
            checkGameOver();
        }
    }
}

bool GameState::useHint(int& row1, int& col1, int& row2, int& col2) {
    if (hintsLeft <= 0) return false;
    if (board.findAnyRemainingPair(row1, col1, row2, col2)) {
        hintsLeft--;
        return true;
    }
    return false;
}


void GameState::checkGameOver() {
    if (config.maxLives > 0 && livesLeft <= 0) {
        gameOver = true;
    }
}

void GameState::checkWin() {
    if (board.allPairsFound()) {
        win = true;
    }
}


int GameState::getRows() const {
	return board.getRows();
}

int GameState::getCols() const {
	return board.getCols();
}

CardState GameState::getCardState(int row, int col) const {
	return board.getCardState(row, col);
}

int GameState::getCardValue(int row, int col) const {
	return board.getCardValue(row, col);
}

int GameState::getLivesLeft() const {
	return livesLeft;
}

int GameState::getHintsLeft() const {
	return hintsLeft;
}

float GameState::getTimeLeft() const {
	return timeLeft;
}

int GameState::getMoves() const {
	return moves;
}

int GameState::getPairsFound() const {
	return pairsFound;
}

int GameState::getTotalPairs() const {
	return (config.rows * config.cols) / 2;
}

bool GameState::isGameOver() const {
	return gameOver;
}

bool GameState::isWin() const {
	return win;
}

bool GameState::isWaitingForSecond() const {
	return waitingForSecond;
}
bool GameState::isMemoryMode() const { 
    return memoryMode; 
}