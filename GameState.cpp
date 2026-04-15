#include "GameState.hpp"
#include<iostream>
using namespace std;

GameState::GameState(int level) :
	config(getLevelConfig(level)),
	board(config.rows, config.cols),
	waitingForSecond(false),
	firstRow(-1), firstCol(-1),
	gameOver(false), win(false) {
	reset();
	cout << "GameState ñîçäàí äëÿ óðîâíÿ " << level << endl;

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
	win = false;
	cout << "Èãðà ñáðîøåíà" << endl;
}
void GameState::onCardClick(int row, int col) {
	// ÂÐÅÌÅÍÍÀß ÇÀÃËÓØÊÀ
	cout << "Êëèê ïî êàðòî÷êå (" << row << "," << col << ")" << endl;
}
void GameState::onTimeClick(float deltaTime) {
	// ÂÐÅÌÅÍÍÀß ÇÀÃËÓØÊÀ
}

bool GameState::useHint(int& row1, int& col1, int& row2, int& col2) {
	// ÂÐÅÌÅÍÍÀß ÇÀÃËÓØÊÀ
	return false;
}


void GameState::checkGameOver() {
	// Âðåìåííàÿ çàãëóøêà
}

void GameState::checkWin() {
	// Âðåìåííàÿ çàãëóøêà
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