#include "BoardModel.hpp"
#include "raylib.h"
#include <vector>
#include <random>
#include <iterator>


int BoardModel::boardHeight = 8;
int BoardModel::boardWidth = 8;
Cell BoardModel::board[BoardModel::MAX_BOARD_WIDTH][BoardModel::MAX_BOARD_HEIGHT] = {};
void BoardModel::update() {
	if (gameState == GameState::PLAYING && !isFirstClick) {
		elapsedTime += GetFrameTime();   // stops on win, loss and pause
	}
}
void BoardModel::initializeBoard() {
	
	for (int x = 0; x < boardHeight; x++) {
		for (int y = 0; y < boardWidth; y++) {
			board[x][y] = Cell(true, false, Cell::State::NONE);
		}
	}
};

void BoardModel::generateRandomMines() {
	//vector of all cell positions
	std::vector<std::pair<int, int>> positions;

	for (int x = 0; x < boardHeight; x++) {
		for (int y = 0; y < boardWidth; y++) {
			positions.push_back({ x, y });
		}
	}

	//vector for randomly selected mine positions
	std::vector<std::pair<int, int>> minePositions;

	//creating and seeding random 
	std::random_device rd;
	std::mt19937 ran(rd());


	//getting random elements in the cell array and adding them to the vector
	std::sample(positions.begin(),positions.end(),std::back_inserter(minePositions),totalMines,ran);

	//looping through selected positions and setting them to mines
	for (const auto& position : minePositions) {
		board[position.first][position.second].isMine = true;
	}

	
};

void BoardModel::startGame() {
	initializeBoard();
	leftClicks = 0;
	rightClicks = 0;
	elapsedTime = 0.0f;
	isFirstClick = true;
	

	gameState = GameState::PLAYING;
}



int BoardModel::nearbyMinesCount(int x, int y){
	int count = 0;
	for (int i = -1; i <= 1; i++) {
		for (int j = -1; j <= 1; j++) {
			if (i == 0 && j == 0) continue;

			int ix = x + i;
			int jy = y + j;


			if (isPointValid(ix, jy) && board[ix][jy].isMine) count++;		
		}
	}
	return count;
};

void BoardModel::onFirstClick(int x, int y){
	do {
		for (int i = 0; i < boardHeight; i++)
			for (int j = 0; j < boardWidth; j++)
				board[i][j].isMine = false;
		generateRandomMines();
	} while (board[x][y].isMine);

	isFirstClick = false;
};

void BoardModel::revealCellAt(int x, int y){
	if (isFirstClick) {
		onFirstClick(x, y);
	}

	
	board[x][y].isHidden = false;
	if (board[x][y].isMine) {
		onGameLost();
	}
	

	if (nearbyMinesCount(x, y) == 0 && !board[x][y].isMine) {
		for (int i = -1; i <= 1; i++) {
			for (int j = -1; j <= 1; j++) {
				int ix = x + i;
				int jy = y + j;

				// Skip the current cell, flagged cells, and already revealed cells
				if (!isPointValid(ix, jy)) continue;
				if (i == 0 && j == 0 || !board[ix][jy].isHidden || board[ix][jy].state == Cell::State::FLAGGED)   continue;

				

				revealCellAt(ix, jy);
				
			}
		}
	}

	checkForWinCondition();
};

int BoardModel::nearbyFlagsCount(int x, int y) const {
	int count = 0;
	for (int i = -1; i <= 1; i++) {
		for (int j = -1; j <= 1; j++) {
			if (i == 0 && j == 0) continue;
			if (isPointValid(x + i, y + j) && board[x + i][y + j].state == Cell::State::FLAGGED) count++;
		}
	}
	return count;
}

void BoardModel::chordCellAt(int x, int y) {
	if (board[x][y].isHidden || board[x][y].isMine) return;

	int number = nearbyMinesCount(x, y);
	if (number == 0 || nearbyFlagsCount(x, y) != number) return;

	for (int i = -1; i <= 1; i++) {
		for (int j = -1; j <= 1; j++) {
			int ix = x + i;
			int jy = y + j;

			if (!isPointValid(ix, jy)) continue;
			if (!board[ix][jy].isHidden || board[ix][jy].state == Cell::State::FLAGGED) continue;

			revealCellAt(ix, jy);

			if (gameState == GameState::LOST) return;
		}
	}
}


void BoardModel::setDifficulty(Difficulty difficulty) {
	this->difficulty = difficulty;

	switch (difficulty)
	{
	case BoardModel::Difficulty::EASY:
		boardHeight = 9;
		boardWidth = 9;
		totalMines = 10;
		break;
	case BoardModel::Difficulty::MEDIUM:
		boardHeight = 16;
		boardWidth = 16;
		totalMines = 40;
		break;
	case BoardModel::Difficulty::HARD:
		boardHeight = 16;
		boardWidth = 32;
		totalMines = 99;
		break;
	default:
		break;
	}
}

void BoardModel::setCellHidden(int x, int y, bool isHidden) {
	board[x][y].isHidden = isHidden;
};

void BoardModel::onGameLost() {
	gameState = GameState::LOST;
	markAllWrongFlags();
};

void BoardModel::onGameWon() {
	gameState = GameState::WON;
	flagAllMines();
};

void BoardModel::checkForWinCondition() {
	if (isWinConditionMet()) {
		onGameWon();
	}
};

void BoardModel::markAllWrongFlags() {
	for (int i = 0; i < boardHeight; i++) {
		for (int j = 0; j < boardWidth; j++) {
			if (board[i][j].state == Cell::State::FLAGGED && !board[i][j].isMine) {
				board[i][j].state = Cell::State::UNSURE;
			}
		}
	}
};

bool BoardModel::isWinConditionMet() const {
	for (int i = 0; i < boardHeight; i++) {
		for (int j = 0; j < boardWidth; j++) {
			if (board[i][j].isHidden && !board[i][j].isMine) {
				return false;
			}
		}
	}
	return true;
}

void BoardModel::flagAllMines() {
	for (int i = 0; i < boardHeight; i++) {
		for (int j = 0; j < boardWidth; j++) {
			if (board[i][j].isMine) {
				board[i][j].state = Cell::State::FLAGGED;
			}
		}
	}
};

int BoardModel::minesRemaining() const {
	int flags = 0;
	for (int i = 0; i < boardHeight; i++) {
		for (int j = 0; j < boardWidth; j++) {
			if (board[i][j].state == Cell::State::FLAGGED) flags++;
		}
	}
	return totalMines - flags;   
}

int BoardModel::hiddenCount() const {
	int count = 0;
	for (int i = 0; i < boardHeight; i++)
		for (int j = 0; j < boardWidth; j++)
			if (board[i][j].isHidden) count++;
	return count;
}

void BoardModel::setCellState(int x, int y, Cell::State state) {
	board[x][y].state = state;	
};

Cell BoardModel::getCellAt(int x, int y){
	return BoardModel::board[x][y];
};

bool BoardModel::isPointValid(int x, int y) const {
	return x >= 0 && x < BoardModel::boardHeight && y >= 0 && y < BoardModel::boardWidth;
};
