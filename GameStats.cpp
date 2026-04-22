#include "GameStats.h"

GameStats::GameStats()
{
    totalPairs = 0;
    foundPairs = 0;
    moves = 0;
    lives = 0;
    hints = 0;
    moveTimeLimit = 0;
    penaltyTime = 0;
}

// ================= ”–Œ¬Õ» =================

void GameStats::initEasy()
{
    totalPairs = 8;
    foundPairs = 0;
    moves = 0;

    lives = -1;
    hints = 3;

    moveTimeLimit = 0;
    penaltyTime = 0;

    gameClock.restart();
}

void GameStats::initMedium()
{
    moveTimer.start();

    totalPairs = 18;
    foundPairs = 0;
    moves = 0;

    lives = 10;
    hints = 2;

    moveTimeLimit = 30.0f;
    penaltyTime = 2.0f;

    gameClock.restart();
    moveTimer.reset();
}

void GameStats::initHard()
{
    moveTimer.start();

    totalPairs = 32;
    foundPairs = 0;
    moves = 0;

    lives = 5;
    hints = 1;

    moveTimeLimit = 15.0f;
    penaltyTime = 3.0f;

    gameClock.restart();
    moveTimer.reset();
}

// ================= ÀŒ√» ¿ =================

void GameStats::resetMoveTimer()
{
    moveTimer.reset();
}

void GameStats::addMove()
{
    moves++;
}

void GameStats::addPair()
{
    foundPairs++;
    resetMoveTimer();
}

void GameStats::wrongPair()
{
    if (lives > 0)
        lives--;

    moveTimer.reset();
}

// ================= œ–Œ¬≈– » =================

bool GameStats::isOutOfLives() const
{
    return lives == 0;
}

bool GameStats::isTimeOut() const
{
    if (moveTimeLimit == 0)
        return false;

    return moveTimer.getElapsed() > moveTimeLimit;
}

// ================= √≈““≈–€ =================

int GameStats::getFoundPairs() const
{
    return foundPairs;
}

int GameStats::getRemainingPairs() const
{
    return totalPairs - foundPairs;
}

int GameStats::getMoves() const
{
    return moves;
}

int GameStats::getLives() const
{
    return lives;
}

int GameStats::getHints() const
{
    return hints;
}

float GameStats::getGameTime() const
{
    return gameClock.getElapsedTime().asSeconds();
}

float GameStats::getMoveTimeLeft() const
{
    if (moveTimeLimit <= 0)
        return 0;

    return moveTimeLimit - moveTimer.getElapsed();
}

void GameStats::useHint()
{
    if (hints > 0)
        hints--;
}