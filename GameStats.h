#pragma once
#include <SFML/System.hpp>
#include "Timer.h"

class GameStats
{
private:
    int totalPairs;        // всего пар
    int foundPairs;        // найдено
    int moves;             // ходы

    int lives;             // жизни (0 = нет ограничения)
    int hints;             // подсказки

    float moveTimeLimit;   // лимит времени на ход
    float currentMoveTime; // текущее время хода
    float penaltyTime;     // штраф

    sf::Clock gameClock;   // общее время игры
    Timer moveTimer; // таймер хода

public:
    GameStats();

    void initEasy();
    void initMedium();
    void initHard();

    void resetMoveTimer();

    void update();

    void addMove();
    void addPair();

    void wrongPair();

    bool isOutOfLives() const;
    bool isTimeOut() const;

    int getFoundPairs() const;
    int getRemainingPairs() const;
    int getMoves() const;
    int getLives() const;
    int getHints() const;

    float getGameTime() const;
    float getMoveTimeLeft() const;

    void useHint();
};