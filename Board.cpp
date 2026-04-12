#include "Board.hpp"
#include<algorithm>
#include<random>
#include<ctime>
using namespace std;

Board::Board(int r, int c) : rows(r), cols(c) {
	initEmpty();
	srand(static_cast<unsigned int>(time(nullptr)));
}
int Board::getRows()const {
	return rows;
};
int Board::getCols()const {
	return cols;
};
CardState Board::getCardState(int row, int col)const {
	return grid[row][col].getState();
};
int Board::getCardValue(int row, int col)const {
	return grid[row][col].getValue();
};
void Board::initEmpty() {
	for (int i = 0; i < max_rows; i++) {
		for (int j = 0; j < max_cols; j++) {
			grid[i][j] = Card();
		}
	}
};
void Board::generatePairs() {
	int totalCards = rows * cols;
	int pairs = totalCards / 2;
	int* values = new int[totalCards];

	int index = 0;
	for (int i = 1; i <= pairs; i++) {
		values[index++] = i;
		values[index++] = i;
	}

	for (int i = totalCards - 1; i > 0; i--) {
		int j = rand() % (i + 1);
		int temp = values[i];
		values[i] = values[j];
		values[j] = temp;
	}

	index = 0;
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			grid[i][j].setValue(values[index++]);
			grid[i][j].hide();
		}
	}

	delete[] values;
}
void Board::shuffleBoard() {
	int totalCards = rows * cols;
	int* values = new int[totalCards];
	int count = 0;

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (!grid[i][j].isMatched()) {
				values[count++] = grid[i][j].getValue();
			}
		}
	}

	for (int i = count - 1; i > 0; i--) {
		int j = rand() % (i + 1);
		int temp = values[i];
		values[i] = values[j];
		values[j] = temp;
	}

	int index = 0;
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (!grid[i][j].isMatched()) {
				grid[i][j].setValue(values[index++]);
				grid[i][j].hide();
			}
		}
	}

	delete[] values;
}
bool Board::revealCard(int row, int col) {
	if (grid[row][col].isRevealed() or grid[row][col].isMatched()) {
		return false;
	}
	grid[row][col].reveal();
	return true;
}
void Board::hideCard(int row, int col) {
	if (!grid[row][col].isMatched()) {
		grid[row][col].hide();
	}
}
void Board::removePair(int row1, int col1, int row2, int col2) {
	grid[row1][col1].match();
	grid[row2][col2].match();
}
bool Board::checkMatch(int row1, int col1, int row2, int col2) const {
	return grid[row1][col1].getValue() == grid[row2][col2].getValue();
}
bool Board::allPairsFound() const {
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (!grid[i][j].isMatched()) {
				return false;
			}
		}
	}
	return true;
}
int Board::getRevealedCount() const {
	int count = 0;
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (grid[i][j].isRevealed()) {
				count++;
			}
		}
	}
	return count;
}
void Board::forceHideAllRevealed() {
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (grid[i][j].isRevealed()) {
				grid[i][j].hide();
			}
		}
	}
}
bool Board::findAnyRemainingPair(int& row1, int& col1, int& row2, int& col2) const {
	for (int i1 = 0; i1 < rows; i1++) {
		for (int j1 = 0; j1 < cols; j1++) {
			if (grid[i1][j1].isMatched()) {
				continue;
			}
			int val = grid[i1][j1].getValue();
			for (int i2 = 0; i2 < rows; i2++) {
				for (int j2 = 0; j2 < cols; j2++) {
					if (i1 == i2 and j1 == j2) {
						continue;
					}
					if (grid[i2][j2].isMatched()) {
						continue;
					}
					if (grid[i2][j2].getValue() == val) {
						row1 = i1;
						col1 = j1;
						row2 = i2;
						col2 = j2;
						return true;
					}
				}
			}
		}
	}
	return false;
}