#include <vector>
#include <cassert>
#include "BoardValidation.h"
#include "Board.h"
#include <iostream>
#include <thread>
#include <chrono>
#include "Timer.h"
#include "Hint.h"

void testValidation()
{
    std::vector<int> valid = { 1,1,2,2 };
    std::vector<int> invalid = { 1,1,1,2 };

    assert(BoardValidation::validate(valid) == true);
    assert(BoardValidation::validate(invalid) == false);

    std::cout << "testValidation passed \n";
}

void testBoard()
{
    Board board(4, 4);

    board.generatePairs();

    assert(board.getRows() == 4);
    assert(board.getCols() == 4);

    // Проверим открытие
    bool opened = board.revealCard(0, 0);
    assert(opened);

    // Повторное открытие нельзя
    assert(!board.revealCard(0, 0));

    std::cout << "testBoard passed \n";
}

void testCard()
{
    Card card;

    card.setValue(5);
    assert(card.getValue() == 5);

    card.reveal();
    assert(card.isRevealed());

    card.hide();
    assert(!card.isRevealed());

    card.match();
    assert(card.isMatched());

    std::cout << "testCard passed \n";
}

void testTimer()
{
    Timer timer(2); // 2 секунды
    timer.start();

    std::this_thread::sleep_for(std::chrono::seconds(1));

    assert(timer.getElapsed() >= 1);
    assert(timer.getRemaining() <= 2);

    std::this_thread::sleep_for(std::chrono::seconds(2));

    assert(timer.isTimeUp());

    std::cout << "testTimer passed \n";
}

void testHint()
{

    Board board(4, 4);
    board.generatePairs();

    GameStats stats;
    stats.initEasy();

    int r1, c1, r2, c2;

    bool result = Hint::useHint(board, stats, r1, c1, r2, c2);

    assert(result);
    assert(stats.getHints() == 2); // было 3 стало 2

    std::cout << "testHint passed \n";
}