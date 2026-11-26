#include "BoardModel.hpp"
#include <vector>
#include <random>
#include <iterator>

void BoardModel::update() {
	//no need to update the model every frame, only when the user interacts with it
}
void BoardModel::initializeBoard() {
	for (int x = 0; x < BoardModel::BOARD_WIDTH; x++) {
		for (int y = 0; y < BoardModel::BOARD_HEIGHT; y++) {
			board[x][y] = Cell(true, false, Cell::State::NONE);
		}
	}
};

void BoardModel::generateRandomMines() {
	//vector of all cell positions
	std::vector<std::pair<int, int>> positions;

	for (int x = 0; x < BOARD_WIDTH; x++) {
		for (int y = 0; y < BOARD_HEIGHT; y++) {
			positions.push_back({ x, y });
		}
	}

	//vector for randomly selected mine positions
	std::vector<std::pair<int, int>> minePositions;

	//creating and seeding random 
	std::random_device rd;
	std::mt19937 ran(rd());


	//getting random elements in the cell array and adding them to the vector
	std::sample(positions.begin(),positions.end(),std::back_inserter(minePositions),TOTAL_MINES,ran);

	//looping through selected positions and setting them to mines
	for (const auto& position : minePositions) {
		board[position.first][position.second].isMine = true;
	}

	gameState = GameState::PLAYING;
};

void BoardModel::startGame() {
	initializeBoard();
	generateRandomMines();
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

void BoardModel::revealCellAt(int x, int y){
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
				if (i == 0 && j == 0 || !board[ix][jy].isHidden || board[ix][jy].state == Cell::State::FLAGGED)   continue;

				

				if (isPointValid(ix, jy)) revealCellAt(ix, jy);
				
			}
		}
	}

	checkForWinCondition();
};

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
	for (int i = 0; i < BOARD_WIDTH; i++) {
		for (int j = 0; j < BOARD_HEIGHT; j++) {
			if (board[i][j].state == Cell::State::FLAGGED && !board[i][j].isMine) {
				board[i][j].state = Cell::State::UNSURE;
			}
		}
	}
};

bool BoardModel::isWinConditionMet() const {
	for (int i = 0; i < BOARD_WIDTH; i++) {
		for (int j = 0; j < BOARD_HEIGHT; j++) {
			if (board[i][j].isHidden && !board[i][j].isMine) {
				return false;
			}
		}
	}
	return true;
}

void BoardModel::flagAllMines() {
	for (int i = 0; i < BOARD_WIDTH; i++) {
		for (int j = 0; j < BOARD_HEIGHT; j++) {
			if (board[i][j].isMine) {
				board[i][j].state = Cell::State::FLAGGED;
			}
		}
	}
};

void BoardModel::setCellState(int x, int y, Cell::State state) {
	board[x][y].state = state;	
};

Cell BoardModel::getCellAt(int x, int y){
	return BoardModel::board[x][y];
};

bool BoardModel::isPointValid(int x, int y) const {
	return x >= 0 && x < BoardModel::BOARD_WIDTH && y >= 0 && y < BoardModel::BOARD_HEIGHT;
};
