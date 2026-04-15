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
	bool gameOver;
	bool win;
	void checkWin();
	void checkGameOver();

public:
	GameState(int level);
	void onCardClick(int row, int col);
	void onTimeClick(float deltaTime);
	bool useHint(int& row1, int& col1, int& row2, int& col2);
	void reset();
	
	int getRows()const;
	int getCols()const;
	CardState getCardState(int row, int col)const;
	int getCardValue(int row, int col)const;

	int getLivesLeft()const;
	int getHintsLeft()const;
	float getTimeLeft()const;
	int getMoves()const;
	int getPairsFound()const;
	int getTotalPairs()const;

	bool isGameOver()const;
	bool isWin()const;
	bool isWaitingForSecond()const;

};
#endif