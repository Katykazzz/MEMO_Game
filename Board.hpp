#ifndef BOARD_HPP
#define BOARD_HPP
#include <vector>
#include "Card.hpp"
using namespace std;

class Board {
private:
	static const int max_rows = 8;
	static const int max_cols = 8;
	Card grid[max_rows][max_cols];
	int rows;
	int cols;
public:
	Board(int r, int c);
	~Board() = default;

	int getRows() const;
	int getCols() const;
	CardState getCardState(int row, int col) const;
	int getCardValue(int row, int col) const;

	void initEmpty();
	void generatePairs();
	void shuffleBoard();

	bool revealCard(int row, int col);
	void hideCard(int row, int col);
	void removePair(int row1, int col1, int row2, int col2);
	bool checkMatch(int row1, int col1, int row2, int col2) const;
	bool allPairsFound() const;
	int getRevealedCount() const;
	void forceHideAllRevealed();
	bool findAnyRemainingPair(int& row1, int& col1, int& row2, int& col2) const;

};
#endif