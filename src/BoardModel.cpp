#include "BoardModel.hpp"
#include "raylib.h"
#include <vector>
#include <random>
#include <iterator>



// Variable definitions for static members of BoardModel so they can be edited in runtime.
int BoardModel::boardHeight = 8;
int BoardModel::boardWidth = 8;
Cell BoardModel::board[BoardModel::MAX_BOARD_WIDTH][BoardModel::MAX_BOARD_HEIGHT] = {};

// Override the update method from GameModel to update the elapsed time.
void BoardModel::update() {
	// stops on win, loss and pause
	if (gameState == GameState::PLAYING && !isFirstClick) {
		elapsedTime += GetFrameTime();   
	}
}

//Setting all values in the board to default values, creating a grid of cells with no mines and all cells hidden.
void BoardModel::initializeBoard() {
	
	for (int x = 0; x < boardHeight; x++) {
		for (int y = 0; y < boardWidth; y++) {
			board[x][y] = Cell(true, false, Cell::State::NONE);
		}
	}
};

// Creating vector of random spots in the board to place mines.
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


// Starts a new game by initializing the board, resetting click counts and elapsed time, and setting the first click flag.
void BoardModel::startGame() {
	initializeBoard();
	leftClicks = 0;
	rightClicks = 0;
	elapsedTime = 0.0f;
	isFirstClick = true;
	

	gameState = GameState::PLAYING;
}


// Loops through the cells adjacent to the specified coordinates and counts how many of them are mines, returning that count.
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


// While loop that generates random mine positions until the first clicked cell is not a mine, ensuring that the first click is never a mine. Then sets the isFirstClick flag to false.
void BoardModel::onFirstClick(int x, int y){
	do {
		for (int i = 0; i < boardHeight; i++)
			for (int j = 0; j < boardWidth; j++)
				board[i][j].isMine = false;
		generateRandomMines();
	} while (board[x][y].isMine);

	isFirstClick = false;
};


//Checks for first click. Reveals the cell at the specified coordinates. If cell is mine, call onGameLost(). Then, loops through adjacent cells and recusively reveals them.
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

				
				if (!isPointValid(ix, jy)) continue;
				// Skip the current cell, flagged cells, and already revealed cells
				if (i == 0 && j == 0 || !board[ix][jy].isHidden || board[ix][jy].state == Cell::State::FLAGGED)   continue;

				

				revealCellAt(ix, jy);
				
			}
		}
	}

	checkForWinCondition();
};

// Loops through the cells adjacent to the specified coordinates and counts how many of them are flagged, returning that count.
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

// Reveals all hidden cells adjacent to the specified coordinates if the number of flags around it is equal to the number of mines around it.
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

//Setting difficulty value and adjusting board dimensions and total mines accordingly.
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

//setting game state to lost and calling markAllWrongFlags();
void BoardModel::onGameLost() {
	gameState = GameState::LOST;
	markAllWrongFlags();
};

//setting game state to won and calling flagAllMines();
void BoardModel::onGameWon() {
	gameState = GameState::WON;
	flagAllMines();
};

// Calls isWinConditionMet() and sets the game state to won if the condition is met.
void BoardModel::checkForWinCondition() {
	if (isWinConditionMet()) {
		onGameWon();
	}
};

// Loops through the cells on the board and sets the state of all mine cells to FLAGGED.
void BoardModel::markAllWrongFlags() {
	for (int i = 0; i < boardHeight; i++) {
		for (int j = 0; j < boardWidth; j++) {
			if (board[i][j].state == Cell::State::FLAGGED && !board[i][j].isMine) {
				board[i][j].state = Cell::State::UNSURE;
			}
		}
	}
};

// Loops through the cells on the board and checks if all non-mine cells are revealed. If any non-mine cell is still hidden, returns false. If all non-mine cells are revealed, returns true.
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


// Loops through the cells on the board and sets the state of all mine cells to FLAGGED.
void BoardModel::flagAllMines() {
	for (int i = 0; i < boardHeight; i++) {
		for (int j = 0; j < boardWidth; j++) {
			if (board[i][j].isMine) {
				board[i][j].state = Cell::State::FLAGGED;
			}
		}
	}
};

// Loops through the cells on the board and counts how many of them are flagged, returning that count.
int BoardModel::minesRemaining() const {
	int flags = 0;
	for (int i = 0; i < boardHeight; i++) {
		for (int j = 0; j < boardWidth; j++) {
			if (board[i][j].state == Cell::State::FLAGGED) flags++;
		}
	}
	return totalMines - flags;   
}

// Loops through the cells on the board and counts how many of them are hidden, returning that count.
int BoardModel::hiddenCount() const {
	int count = 0;
	for (int i = 0; i < boardHeight; i++)
		for (int j = 0; j < boardWidth; j++)
			if (board[i][j].isHidden) count++;
	return count;
}
