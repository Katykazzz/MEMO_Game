#include "Hint.h"

bool Hint::useHint(Board& board, GameStats& stats,
    int& r1, int& c1,
    int& r2, int& c2)
{
    // есть ли подсказки
    if (stats.getHints() <= 0)
        return false;

    // ищем пару
    bool found = board.findAnyRemainingPair(r1, c1, r2, c2);

    if (found)
    {
        stats.useHint(); // уменьшаем количество
        return true;
    }

    return false;
}