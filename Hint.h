#pragma once
#include "Board.h"
#include "GameStats.h"

class Hint
{
public:
    // возвращает true, если подсказка найдена
    static bool useHint(Board& board, GameStats& stats,
        int& r1, int& c1,
        int& r2, int& c2);
};