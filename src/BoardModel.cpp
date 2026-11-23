#include "BoardModel.hpp"
#include <vector>
#include <utility>
#include <algorithm>
#include <random>
#include <iterator>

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
};


bool BoardModel::isMineAt(int x, int y) const{
	return BoardModel::board[x][y].isMine;
};

int BoardModel::nearbyMinesCount(int x, int y) const {
	int count = 0;
	for (int dx = -1; dx <= 1; dx++) {
		for (int dy = -1; dy <= 1; dy++) {
			if (dx == 0 && dy == 0) continue;

			int nx = x + dx;
			int ny = y + dy;


			if (isPointValid(nx, ny) && board[nx][ny].isMine) {
				count++;
			}

		}
	}
	return count;
};

void BoardModel::revealCellAt(int x, int y) {
	board[x][y].isHidden = false;

	if (nearbyMinesCount(x, y) == 0 && !board[x][y].isMine) {
		for (int dx = -1; dx <= 1; dx++) {
			for (int dy = -1; dy <= 1; dy++) {
				int nx = x + dx;
				int ny = y + dy;
				if (dx == 0 && dy == 0 || !board[nx][ny].isHidden || board[nx][ny].state == Cell::State::FLAGGED)   continue;

				

				if (isPointValid(nx, ny)) {
					revealCellAt(nx, ny);
				}
			}
		}
	}
	
};

void BoardModel::setCellState(int x, int y, Cell::State state) {
	board[x][y].state = state;
};

Cell BoardModel::getCellAt(int x, int y) const {
	return BoardModel::board[x][y];
};

bool BoardModel::isPointValid(int x, int y) const {
	return x >= 0 && x < BoardModel::BOARD_WIDTH && y >= 0 && y < BoardModel::BOARD_HEIGHT;
};
